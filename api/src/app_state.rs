use crate::errors::{Errors, LogAndReturn};
use crate::monitor::{Agent, JsonString, Loop, MonitorInfo, MonitorStrat, StratToLoop};
use crate::monitor::{MonitorEntry};
use axum::http::StatusCode;
use helpers::config::Config;
use helpers::logger::{Logger, LoggerMode};
use std::collections::{HashMap, VecDeque};
use std::net::Ipv4Addr;
use std::path::PathBuf;
use std::sync::{Arc, Mutex};
use std::time::{Duration, Instant};
use chrono::Local;
use sysinfo::System;
use tokio_util::sync::CancellationToken;
use uuid::Uuid;
use sha2::{Digest, Sha256};
use crate::db::Db;

#[derive(Clone)]
pub struct AppState {
    pub logger: Arc<Logger>,
    pub config: Arc<Config>,
    pub started_at: Instant,
    pub system: Arc<Mutex<System>>,
    pub monitor_entries: Arc<Mutex<HashMap<Uuid, MonitorEntry>>>,
    pub shutdown: CancellationToken,
    pub running_loops: Arc<Mutex<Vec<Loop>>>,
    pub agents: Arc<Mutex<Vec<Agent>>>,
    pub db: Db
}

impl AppState {
    pub async fn start_monitor(&self, requester: Ipv4Addr, interval_sec: u64, timeout: Duration, logging: bool, strat: MonitorStrat) -> Result<Uuid, StatusCode> {
        let strat = match strat {
            MonitorStrat::Heartbeat { mac } => MonitorStrat::Heartbeat { mac: AppState::normalize_mac(&mac) },
            other => other,
        };

        let id = match &strat {
            MonitorStrat::Heartbeat { mac } => self.get_agent_with_mac(mac.clone()).log_and_return(&self.logger)?.id,
            _ => Uuid::new_v4(),
        };

        if self.get_entry(id).is_ok() {
            return Err(StatusCode::CONFLICT)
        }

        let now = Local::now();
        let log_file = format!("{}_loop-{}.log", now.format("%Y-%m-%d"), id);

        let entry = MonitorEntry {
            ip_requester: requester,
            interval_sec,
            history: VecDeque::new(),
            strategy: strat,
            paused: false,
            timeout,
            log_file,
            logging
        };

        self.db.insert_monitor(entry.clone(), id).await.log_and_return(&self.logger)?;

        {
            let mut map = self.monitor_entries.lock().map_err(|_| StatusCode::INTERNAL_SERVER_ERROR)?;
            map.insert(id, entry.clone());
        }

        self.spawn_loop(id).log_and_return(&self.logger)?;

        let info = MonitorInfo::from_entry(id, &entry);
        if entry.logging {
            self.logger.monitor_log(format!("monitor with id '{}' started successfully", id).as_str(), &entry.log_file, LoggerMode::Info);
            self.logger.monitor_log(info.to_json_string().as_str(), &entry.log_file, LoggerMode::Info);
        }

        Ok(id)
    }

    pub fn get_entry(&self, id: Uuid) -> Result<MonitorEntry, Errors> {
        let map = self.monitor_entries.lock().unwrap();

        let Some(entry) = map.get(&id) else {
            return Err(Errors::EntryNotFound { id });
        };

        Ok(entry.clone())
    }


    pub fn get_loop_ct(&self, id: Uuid) -> Result<CancellationToken, Errors> {
        let loops = self.running_loops.lock().unwrap();

        let Some(running) = loops.iter().find(|l| l.id == id) else {
            return Err(Errors::LoopNotFound { id });
        };

        Ok(running.ct.clone())
    }

    pub async fn stop_monitor(&self, id: Uuid) -> Result<(), Errors> {
        let entry = self.get_entry(id)?;
        {
            let mut map = self.monitor_entries.lock().unwrap();
            let mut loops = self.running_loops.lock().unwrap();

            if map.remove(&id).is_none() {
                return Err(Errors::EntryNotFound { id });
            }

            if let Some(index) = loops.iter().position(|l| l.id == id) {
                loops.remove(index).ct.cancel();
            }
        }

        self.db.delete_monitor(id).await.map_err(|e| Errors::DBDeleteError {table: "monitors".to_string(), e: e.to_string()})?;

        if entry.logging {
            self.logger.monitor_log(format!("monitor with id {} was stopped and removed", id).as_str(), &entry.log_file, LoggerMode::Info);

            match entry.strategy {
                MonitorStrat::Heartbeat { mac } => {
                    let _ = match self.get_agent_with_mac(mac) {
                        Ok(_) => {
                            self.logger.monitor_log("agent for this monitor is still available", &entry.log_file, LoggerMode::Info);
                        },
                        Err(_) => {
                            self.logger.monitor_log("agent for this monitor is not available", &entry.log_file, LoggerMode::Info);
                        }
                    };
                },
                _ => {}
            }
        }

        Ok(())
    }

    pub async fn pause_monitor(&self, id: Uuid) -> Result<(), Errors> {
        let entry = {
            let mut map = self.monitor_entries.lock().unwrap();
            let mut loops = self.running_loops.lock().unwrap();

            let Some(entry) = map.get_mut(&id) else {
                return Err(Errors::EntryNotFound { id });
            };

            if entry.paused {
                return Err(Errors::AlreadyPaused { id });
            }
            let Some(index) = loops.iter().position(|l| l.id == id) else {
                return Err(Errors::LoopNotFound { id });
            };

            loops.remove(index).ct.cancel();
            entry.set_paused(true);
            entry.clone()
        };

        if let Err(e) = self.db.set_paused(id, true).await {
            self.logger.runtime_log(&format!("db: pause monitor {id} failed: {e}"), LoggerMode::Error);
        }

        if entry.logging {
            self.logger.monitor_log(format!("monitor with id {} was paused", id).as_str(), &entry.log_file, LoggerMode::Info);
        }

        Ok(())
    }

    pub async fn resume_monitor(&self, id: Uuid) -> Result<(), Errors> {
        {
            let mut map = self.monitor_entries.lock().unwrap();

            let Some(entry) = map.get_mut(&id) else {
                return Err(Errors::EntryNotFound { id });
            };

            if !entry.paused {
                return Err(Errors::NotPaused { id });
            }

            entry.set_paused(false);

            if entry.logging {
                self.logger.monitor_log(format!("monitor with id {} was resumed", id).as_str(), &entry.log_file, LoggerMode::Info);
            }
        }

        if let Err(e) = self.db.set_paused(id, false).await {
            self.logger.runtime_log(&format!("db: resume monitor {id} failed: {e}"), LoggerMode::Error);
        }

        self.spawn_loop(id)?;
        Ok(())
    }

    fn spawn_loop(&self, id: Uuid, ) -> Result<(), Errors> {
        let strategy = self.get_entry(id)?.strategy;
        let mut loops = self.running_loops.lock().unwrap();
        let ct = self.shutdown.child_token();
        let handle = tokio::spawn(strategy.clone().run_loop(id, self.clone()));
        loops.push(Loop { id, handle, ct });
        Ok(())
    }

    pub fn get_log_file(&self, id: Uuid) -> Result<PathBuf, Errors> {
        let entry = self.get_entry(id)?;
        let log_dir = self.config.monitor_log_dir.clone();

        let file_name = entry.log_file.clone();

        let log_file = log_dir.join(file_name);

        Ok(log_file)
    }

    pub fn get_agent_token(&self, id: Uuid) -> Result<[u8; 32], Errors> {
        let agent = self.get_agent_with_id(id)?.clone();
        let token = agent.token.clone();

        Ok(token)
    }

    pub fn get_agent_with_id(&self, id: Uuid) -> Result<Agent, Errors> {
        Ok(self.agents.lock().unwrap().iter().find(|a| a.id == id).ok_or(Errors::AgentNotFound { id })?.clone())
    }

    pub fn get_agent_with_mac(&self, mac: String) -> Result<Agent, Errors> {
        let mac = AppState::normalize_mac(mac.as_str());
        Ok(self.agents.lock().unwrap().iter().find(|a| a.mac == mac).ok_or(Errors::AgentMacNotFound { mac })?.clone())
    }

    pub fn hash_token(token: &str) -> [u8; 32] {
        Sha256::digest(token.as_bytes()).into()
    }

    pub fn normalize_mac(mac: &str) -> String {
        mac.chars().filter(|c| c.is_ascii_hexdigit()).collect::<String>().to_lowercase()
    }

    pub fn restore_db_monitors(&self) {
        let to_start: Vec<Uuid> = self.monitor_entries.lock().unwrap()
            .iter()
            .filter(|(_, e)| !e.paused)
            .map(|(id, _)| *id)
            .collect();

        for id in &to_start {
            let _ = self.spawn_loop(*id).log_and_return(&self.logger);
        }

        self.logger.runtime_log(&format!("restored {} monitors from database", to_start.len()), LoggerMode::Info);
    }

    pub async fn register_agent(&self, hostname: String, mac: String, token: [u8; 32]) -> Result<Uuid, Errors> {
        {
            let agents = self.agents.lock().unwrap();

            if agents.iter().any(|a| a.hostname == hostname) {
                return Err(Errors::AgentAlreadyExistsHostname { hostname });
            }
            if agents.iter().any(|a| a.mac == mac) {
                return Err(Errors::AgentAlreadyExistsMAC { mac });
            }
        }

        let id = Uuid::new_v4();
        let agent = Agent { hostname, token, id, beat: None, last_beat: None, mac };

        self.db.insert_agent(agent.clone()).await?;

        self.agents.lock().unwrap().push(agent);

        self.logger.runtime_log(&format!("agent {id} registered"), LoggerMode::Info);

        Ok(id)
    }

    pub async fn delete_agent(&self, id: Uuid) -> Result<(), Errors> {
        {
            let mut agents = self.agents.lock().unwrap();
            if let Some(index) = agents.iter().position(|a| a.id == id) {
                agents.remove(index);
            }
            else { 
                return Err(Errors::AgentNotFound {id})
            }
        }

        self.db.delete_agent(id).await.map_err(|e| Errors::DBDeleteError {table: "agents".to_string(), e: e.to_string()})?;

        match self.stop_monitor(id).await {
            Ok(_) => Ok(()),
            Err(e) => match e {
                Errors::EntryNotFound {id: _} => Ok(()),
                _ => Err(e)
            } 
        }
    }
}

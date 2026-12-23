use crate::agent::Agent;
use crate::client::Client;
use crate::db::Db;
use crate::errors::{Errors, LogAndReturn};
use crate::loops::{Loop, StratToLoop};
use crate::monitor::MonitorEntry;
use crate::monitor::{MonitorInfo, MonitorStrat};
use chrono::Local;
use helpers::config::Config;
use helpers::logger::{Logger, LoggerMode};
use std::collections::{HashMap, VecDeque};
use std::net::Ipv4Addr;
use std::path::PathBuf;
use std::sync::{Arc, Mutex};
use std::time::{Duration, Instant};
use sysinfo::System;
use tokio::task::JoinHandle;
use tokio_util::sync::CancellationToken;
use uuid::Uuid;
use crate::check_results::JsonString;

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
    pub clients: Arc<Mutex<Vec<Client>>>,
    pub db: Db
}

impl AppState {
    /// Start a new monitor:
    /// 1. Prepare strategy: heartbeat -> normalize mac, http -> validate path (invalid -> InvalidDataGiven)
    /// 2. Choose id: heartbeat -> id of agent with this mac (none -> AgentMacNotFound), others -> new UUID
    /// 3. Check that no entry with this id exists (else -> EntryAlreadyExists)
    /// 4. Build MonitorEntry with log file name "<date>_loop-<id>.log"
    /// 5. Insert monitor into DB (on error -> db log + return)
    /// 6. Insert entry into monitor_entries
    /// 7. Spawn loop
    /// 8. If logging: write start message and monitor info to monitor log
    /// 9. Return id
    pub async fn start_monitor(&self, requester: Ipv4Addr, interval_sec: u64, timeout: Duration, logging: bool, strat: MonitorStrat) -> Result<Uuid, Errors> {
        let strat = match strat {
            MonitorStrat::Heartbeat { mac } => MonitorStrat::Heartbeat { mac: AppState::normalize_mac(&mac) },
            MonitorStrat::Http { ip, path, port, https } => {
                if !Self::valid_http_path(&path) {
                    return Err(Errors::InvalidDataGiven {field: "strategy.http.path".to_string(), reason: "invalid http path".to_string()});
                }
                MonitorStrat::Http { ip, path, port, https }
            }
            other => other,
        };

        let id = match &strat {
            MonitorStrat::Heartbeat { mac } => self.get_agent_with_mac(mac.clone())?.id,
            _ => Uuid::new_v4(),
        };

        if self.get_entry(id).is_ok() {
            return Err(Errors::EntryAlreadyExists {id})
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

        self.db.insert_monitor(&entry, id).await.db_log_and_return(&self.logger)?;

        {
            let mut map = self.monitor_entries.lock()
                .map_err(|e| Errors::Unknown {e: e.to_string()})?;

            map.insert(id, entry.clone());
        }

        self.spawn_loop(id)?;

        let info = MonitorInfo::from_entry(id, &entry);
        if entry.logging {
            self.logger.monitor_log(&format!("monitor with id '{}' started successfully", id), &entry.log_file, LoggerMode::Info);
            self.logger.monitor_log(info.to_json_string("info").as_str(), &entry.log_file, LoggerMode::Info);
        }

        Ok(id)
    }

    /// Get a copy of a monitor entry:
    /// 1. Lock monitor_entries
    /// 2. Find entry by id (none -> EntryNotFound)
    /// 3. Return clone
    pub fn get_entry(&self, id: Uuid) -> Result<MonitorEntry, Errors> {
        let map = self.monitor_entries.lock()
            .map_err(|e| Errors::Unknown {e: e.to_string()})?;

        let Some(entry) = map.get(&id) else {
            return Err(Errors::EntryNotFound { id });
        };

        Ok(entry.clone())
    }


    /// Get cancellation token of a running loop:
    /// 1. Lock running_loops
    /// 2. Find loop by id (none -> LoopNotFound)
    /// 3. Return clone of its token
    pub fn get_loop_ct(&self, id: Uuid) -> Result<CancellationToken, Errors> {
        let loops = self.running_loops.lock()
            .map_err(|e| Errors::Unknown {e: e.to_string()})?;

        let Some(running) = loops.iter().find(|l| l.id == id) else {
            return Err(Errors::LoopNotFound { id });
        };

        Ok(running.ct.clone())
    }

    /// Stop and delete a monitor:
    /// 1. Get entry (none -> EntryNotFound)
    /// 2. Lock monitor_entries + running_loops, remove entry (already removed -> EntryNotFound)
    /// 3. Remove loop from running_loops and cancel it (if running)
    /// 4. Delete monitor from DB (on error -> db log + return)
    /// 5. If logging: log stop; for heartbeat monitors also log if the agent still exists
    pub async fn stop_monitor(&self, id: Uuid) -> Result<(), Errors> {
        let entry = self.get_entry(id)?;
        {
            let mut map = self.monitor_entries.lock()
                .map_err(|e| Errors::Unknown {e: e.to_string()})?;

            let mut loops = self.running_loops.lock()
                .map_err(|e| Errors::Unknown {e: e.to_string()})?;

            if map.remove(&id).is_none() {
                return Err(Errors::EntryNotFound { id });
            }

            if let Some(index) = loops.iter().position(|l| l.id == id) {
                loops.remove(index).ct.cancel();
            }
        }

        self.db.delete_monitor(id).await.db_log_and_return(&self.logger)?;

        self.db.delete_history(id).await.db_log_and_return(&self.logger)?;

        if entry.logging {
            self.logger.monitor_log(&format!("monitor with id '{}' was stopped and removed", id), &entry.log_file, LoggerMode::Info);

            match entry.strategy {
                MonitorStrat::Heartbeat { mac } => {
                    match self.get_agent_with_mac(mac) {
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

    /// Pause a monitor:
    /// 1. Get entry (none -> EntryNotFound), already paused -> AlreadyPaused
    /// 2. Check that a loop is running for this id (else -> LoopNotFound)
    /// 3. Set paused = true in DB (on error -> db log + return)
    /// 4. Set paused = true in entry
    /// 5. Remove loop from running_loops and cancel it
    /// 6. If logging: log pause
    pub async fn pause_monitor(&self, id: Uuid) -> Result<(), Errors> {
        let entry = self.get_entry(id)?;

        if entry.paused {
            return Err(Errors::AlreadyPaused { id });
        }

        {
            let loops = self.running_loops.lock().map_err(|e| Errors::Unknown { e: e.to_string() })?;
            if !loops.iter().any(|l| l.id == id) {
                return Err(Errors::LoopNotFound { id });
            }
        }

        self.db.set_paused(id, true).await.db_log_and_return(&self.logger)?;

        {
            let mut map = self.monitor_entries.lock()
                .map_err(|e| Errors::Unknown { e: e.to_string() })?;

            let entry = map.get_mut(&id).ok_or(Errors::EntryNotFound { id })?;

            entry.set_paused(true);

            let mut loops = self.running_loops.lock()
                .map_err(|e| Errors::Unknown { e: e.to_string() })?;

            if let Some(index) = loops.iter().position(|l| l.id == id) {
                loops.remove(index).ct.cancel();
            }
        }

        if entry.logging {
            self.logger.monitor_log(&format!("monitor with id '{}' was paused", id), &entry.log_file, LoggerMode::Info);
        }

        Ok(())
    }

    /// Resume a paused monitor:
    /// 1. Get entry (none -> EntryNotFound), not paused -> NotPaused
    /// 2. Set paused = false in DB (on error -> db log + return)
    /// 3. Lock monitor_entries, check again if paused (parallel resume -> NotPaused), set paused = false
    /// 4. Spawn loop
    /// 5. If logging: log resume
    pub async fn resume_monitor(&self, id: Uuid) -> Result<(), Errors> {
        let entry = self.get_entry(id)?;

        if !entry.paused {
            return Err(Errors::NotPaused { id });
        }

        self.db.set_paused(id, false).await.db_log_and_return(&self.logger)?;

        {
            let mut map = self.monitor_entries.lock()
                .map_err(|e| Errors::Unknown { e: e.to_string() })?;

            let entry = map.get_mut(&id).ok_or(Errors::EntryNotFound { id })?;

            if !entry.paused {
                return Err(Errors::NotPaused { id });
            }

            entry.set_paused(false);
        }

        self.spawn_loop(id)?;

        if entry.logging {
            self.logger.monitor_log(&format!("monitor with id '{}' was resumed", id), &entry.log_file, LoggerMode::Info);
        }
        Ok(())
    }

    /// Spawn the loop task of a monitor:
    /// 1. Get strategy of entry (none -> EntryNotFound)
    /// 2. Lock running_loops
    /// 3. Create child token of the shutdown token
    /// 4. Spawn run_loop task of the strategy
    /// 5. Push Loop {id, handle, ct} into running_loops
    ///    (the task waits in get_loop_ct for this lock, so the Loop is already in the list when it reads it)
    fn spawn_loop(&self, id: Uuid, ) -> Result<(), Errors> {
        let strategy = self.get_entry(id)?.strategy;
        let mut loops = self.running_loops.lock()
            .map_err(|e| Errors::Unknown {e: e.to_string()})?;

        let ct = self.shutdown.child_token();
        let handle = tokio::spawn(strategy.clone().run_loop(id, self.clone()));
        loops.push(Loop { id, handle, ct });
        Ok(())
    }

    /// Get path of a monitor log file:
    /// 1. Get entry (none -> EntryNotFound)
    /// 2. Join monitor_log_dir + entry.log_file
    /// 3. Return path (file existence is not checked here)
    pub fn get_log_file(&self, id: Uuid) -> Result<PathBuf, Errors> {
        let entry = self.get_entry(id)?;
        let log_dir = self.config.monitor_log_dir.clone();

        let file_name = entry.log_file.clone();

        let log_file = log_dir.join(file_name);

        Ok(log_file)
    }

    /// Get a copy of an agent by id:
    /// 1. Lock agents
    /// 2. Find agent by id (none -> AgentNotFound)
    /// 3. Return clone
    pub fn get_agent_with_id(&self, id: Uuid) -> Result<Agent, Errors> {
        Ok(self.agents.lock()
            .map_err(|e| Errors::Unknown {e: e.to_string()})?
            .iter()
            .find(|a| a.id == id)
            .ok_or(Errors::AgentNotFound { id })?
            .clone())
    }

    /// Get a copy of an agent by mac:
    /// 1. Normalize mac
    /// 2. Lock agents
    /// 3. Find agent by mac (none -> AgentMacNotFound)
    /// 4. Return clone
    pub fn get_agent_with_mac(&self, mac: String) -> Result<Agent, Errors> {
        let mac = AppState::normalize_mac(mac.as_str());
        Ok(self.agents.lock()
            .map_err(|e| Errors::Unknown {e: e.to_string()})?
            .iter()
            .find(|a| a.mac == mac)
            .ok_or(Errors::AgentMacNotFound { mac })?
            .clone())
    }

    /// Normalize a mac:
    /// 1. Keep only hex digits (removes ':', '-', spaces, ...)
    /// 2. Convert to lowercase ("AA:BB:CC:DD:EE:FF" -> "aabbccddeeff")
    pub fn normalize_mac(mac: &str) -> String {
        mac.chars().filter(|c| c.is_ascii_hexdigit()).collect::<String>().to_lowercase()
    }

    /// Restart monitors loaded from DB:
    /// 1. Collect ids of all non-paused entries
    /// 2. Spawn loop for each id
    /// 3. Log number of restored monitors
    pub fn restore_db_monitors(&self) -> Result<(), Errors> {
        let to_start: Vec<Uuid> = self.monitor_entries.lock()
            .map_err(|e| Errors::Unknown {e: e.to_string()})?
            .iter()
            .filter(|(_, e)| !e.paused)
            .map(|(id, _)| *id)
            .collect();

        for id in &to_start {
            self.spawn_loop(*id)?;
        }

        self.logger.runtime_log(&format!("restored {} monitors from database", to_start.len()), LoggerMode::Info);

        Ok(())
    }

    /// Register a new agent (mac must already be normalized):
    /// 1. Lock agents, mac already exists -> AgentAlreadyExists
    /// 2. Create new UUID
    /// 3. Build Agent without heartbeat
    /// 4. Insert agent into DB (unique mac violation -> AgentAlreadyExists, other error -> db log + return)
    /// 5. Push agent into agents
    /// 6. Log registration
    /// 7. Return id
    pub async fn register_agent(&self, hostname: String, mac: String) -> Result<Uuid, Errors> {
        {
            let agents = self.agents.lock()
                .map_err(|e| Errors::Unknown {e: e.to_string()})?;

            if agents.iter().any(|a| a.mac == mac) {
                return Err(Errors::AgentAlreadyExists { mac });
            }
        }

        let id = Uuid::new_v4();
        let agent = Agent { hostname, id, beat: None, last_beat: None, mac };

        self.db.insert_agent(&agent).await.db_log_and_return(&self.logger)?;

        self.agents.lock().map_err(|e| Errors::Unknown {e: e.to_string()})?.push(agent);

        self.logger.runtime_log(&format!("agent '{id}' registered"), LoggerMode::Info);

        Ok(id)
    }

    /// Delete an agent:
    /// 1. Delete agent from DB (on error -> db log + return)
    /// 2. Remove agent from agents (none -> AgentNotFound)
    /// 3. Stop monitor with the same id (no monitor -> still Ok)
    pub async fn delete_agent(&self, id: Uuid) -> Result<(), Errors> {
        self.db.delete_agent(id).await.db_log_and_return(&self.logger)?;

        {
            let mut agents = self.agents.lock()
                .map_err(|e| Errors::Unknown {e: e.to_string()})?;

            if let Some(index) = agents.iter().position(|a| a.id == id) {
                agents.remove(index);
            }
            else {
                return Err(Errors::AgentNotFound {id})
            }
        }

        match self.stop_monitor(id).await {
            Ok(_) => {
                self.logger.runtime_log(&format!("Successfully deleted agent with id '{}'", id), LoggerMode::Info);
                Ok(())
            },
            Err(e) => match e {
                Errors::EntryNotFound {id: _} => Ok(()),
                _ => Err(e)
            }
        }
    }

    /// Take all loop handles (for shutdown):
    /// 1. Lock running_loops
    /// 2. Drain all loops -> list is empty afterwards
    /// 3. Return (id, handle) pairs
    pub fn get_all_handles(&self) -> Result<Vec<(Uuid, JoinHandle<Result<(), Errors>>)>, Errors>{
        let handles: Vec<_> = {
            let mut loops = self.running_loops.lock()
                .map_err(|e| Errors::Unknown {e: e.to_string()})?;

            loops.drain(..).map(|l| (l.id, l.handle)).collect()
        };

        Ok(handles)
    }

    /// Validate http path:
    /// 1. Must start with '/' but not with '//'
    /// 2. Max. 255 chars
    /// 3. Only visible ASCII chars (no spaces, no control chars)
    pub fn valid_http_path(path: &str) -> bool {
        path.starts_with('/')
            && !path.starts_with("//")
            && path.len() <= 255
            && path.chars().all(|c| c.is_ascii_graphic())
    }

    /// Get a copy of a client by id:
    /// 1. Lock agents
    /// 2. Find client by id (none -> ClientNotFound)
    /// 3. Return clone
    pub fn get_client_with_id(&self, id: Uuid) -> Result<Client, Errors> {
        Ok(self.clients.lock()
            .map_err(|e| Errors::Unknown {e: e.to_string()})?
            .iter()
            .find(|c| c.id == id)
            .ok_or(Errors::ClientNotFound {id})?
            .clone()
        )
    }

    /// Get index of a client in clients:
    /// 1. Lock clients
    /// 2. Find position by id (none -> ClientNotFound)
    /// 3. Return index (lock is released afterwards -> don't call while holding the clients lock)
    pub fn get_client_index(&self, id: Uuid) -> Result<usize, Errors> {
        self.clients.lock().map_err(|e| Errors::Unknown {e: e.to_string()})?
            .iter().position(|c| c.id == id).ok_or(Errors::ClientNotFound {id})
    }

    /// Register a new client:
    /// 1. Create new UUID
    /// 2. Build Client
    /// 3. Insert client into DB (unique violation -> ClientAlreadyExists, other error -> db log + return)
    /// 4. Push client into clients
    /// 5. Log registration
    /// 6. Return id
    pub async fn register_client(&self, name: String, version: String, platform: String, ip: Ipv4Addr) -> Result<Uuid, Errors> {
        let id = Uuid::new_v4();
        let client = Client {
            name,
            id,
            ip,
            version,
            platform
        };

        self.db.insert_client(&client).await.db_log_and_return(&self.logger)?;

        self.clients.lock().map_err(|e| Errors::Unknown {e: e.to_string()})?.push(client);

        self.logger.runtime_log(&format!("registered client '{}'", id), LoggerMode::Info);

        Ok(id)
    }

    /// Update a client:
    /// 1. Update client in DB (no row -> ClientNotFound, other error -> db log + return)
    /// 2. Get index of client (none -> ClientNotFound)
    /// 3. Lock clients, replace old client with new one
    /// 4. Log update
    pub async fn update_client(&self, client: Client) -> Result<(), Errors> {
        let id = client.id;

        self.db.update_client(&client).await.db_log_and_return(&self.logger)?;

        {
            let index = self.get_client_index(id)?;
            let mut clients = self.clients.lock().map_err(|e| Errors::Unknown { e: e.to_string() })?;
            clients.remove(index);
            clients.push(client);
        }

        self.logger.runtime_log(&format!("updated client with id '{}'", id), LoggerMode::Info);

        Ok(())
    }

    /// Delete a client:
    /// 1. Delete client from DB (no row -> still Ok, error -> db log + return)
    /// 2. Get index of client (none -> ClientNotFound)
    /// 3. Lock clients, remove client
    /// 4. Log deletion
    pub async fn delete_client(&self, id: Uuid) -> Result<(), Errors> {

        self.db.delete_client(id).await.db_log_and_return(&self.logger)?;

        {
            let index = self.get_client_index(id)?;
            let mut clients = self.clients.lock().map_err(|e| Errors::Unknown { e: e.to_string() })?;
            clients.remove(index);
        }

        self.logger.runtime_log(&format!("Successfully deleted client with id '{}'", id), LoggerMode::Info);

        Ok(())
    }

    pub async fn update_agent(&self, id: Uuid, new_hostname: String) -> Result<(), Errors> {
        let old_agent = self.get_agent_with_id(id)?;

        let new_agent = Agent {
            id,
            hostname: new_hostname,
            mac: old_agent.mac,
            beat: old_agent.beat,
            last_beat: old_agent.last_beat,
        };

        self.db.update_agent_hostname(&new_agent).await.db_log_and_return(&self.logger)?;

        {
            let mut agents = self.agents.lock()
                .map_err(|e| Errors::Unknown {e: e.to_string()})?;

            if let Some(index) = agents.iter().position(|a| a.id == id) {
                agents.remove(index);
            }
            else {
                return Err(Errors::AgentNotFound {id})
            }

            agents.push(new_agent);
        }

        self.logger.runtime_log(&format!("updated agent with id '{}'", id), LoggerMode::Info);

        Ok(())
    }
}

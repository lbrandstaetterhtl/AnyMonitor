use std::collections::VecDeque;
use std::future::Future;
use std::net::{Ipv4Addr};
use std::time::{Duration};
use serde::{Deserialize, Serialize};
use serde_json::{json};
use tokio::time::{Interval, MissedTickBehavior};
use uuid::{Uuid};
use crate::app_state::AppState;
use crate::checks::{CheckResult, JsonString};
use crate::errors::{Errors};
use crate::loops::{Loop, StratToLoop};

#[derive(Serialize, Deserialize, Clone, Debug)]
#[serde(rename_all = "lowercase")]
pub enum MonitorStrat {
    Icmp {ip: Ipv4Addr},
    Http { ip: Ipv4Addr, path: String, port: u16, https: bool},
    Tcp { port: u16, ip: Ipv4Addr},
    Heartbeat {mac: String}
}

impl StratToLoop for MonitorStrat {
    fn run_loop(self, id: Uuid, state: AppState) -> impl Future<Output = Result<(), Errors>> + Send {
        let strat = self.clone();

        async move {
            match strat {
                MonitorStrat::Icmp {ip} => Loop::icmp_loop(&state, &id, ip).await,
                MonitorStrat::Http {ip, path, port, https} => Loop::http_loop(&state, &id, ip, port, path, https).await,
                MonitorStrat::Tcp {ip, port} => Loop::tcp_loop(&state, &id, ip, port).await,
                MonitorStrat::Heartbeat {mac: _} => Loop::heartbeat_loop(&state, &id).await,
            }
        }
    }
}

#[derive(Clone)]
pub struct MonitorEntry {
    pub ip_requester: Ipv4Addr,
    pub interval_sec: u64,
    pub history: VecDeque<CheckResult>,
    pub strategy: MonitorStrat,
    pub paused: bool,
    pub timeout: Duration,
    pub logging: bool,
    pub log_file: String
}

impl MonitorEntry {
    pub fn set_paused(&mut self, paused: bool) {
        self.paused = paused;
    }

    pub fn get_ticker(&self) -> Interval {
        let interval = self.interval_sec;

        let mut ticker = tokio::time::interval(Duration::from_secs(interval));
        ticker.set_missed_tick_behavior(MissedTickBehavior::Skip);

        ticker
    }
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct MonitorInfo {
    pub id: Uuid,
    pub ip_requester: Ipv4Addr,
    pub interval_sec: u64,
    pub strategy: MonitorStrat,
    pub results: usize,
    pub latest: Option<CheckResult>,
    pub paused: bool
}

impl JsonString for MonitorInfo {
    fn to_json_string(&self) -> String {
        let json = json!({ "info": self });
        serde_json::to_string_pretty(&json).unwrap_or_default()
    }
}

impl MonitorInfo {
    pub fn from_entry(id: Uuid, entry: &MonitorEntry) -> Self {
        Self {
            id,
            ip_requester: entry.ip_requester,
            interval_sec: entry.interval_sec,
            strategy: entry.strategy.clone(),
            results: entry.history.len(),
            latest: entry.history.back().cloned(),
            paused: entry.paused
        }
    }
}
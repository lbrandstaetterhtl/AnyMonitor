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
    /// Start loop for this strategy:
    /// 1. Clone strategy
    /// 2. Return future that runs the matching loop (icmp / http / tcp / heartbeat)
    ///    (spawned by AppState::spawn_loop)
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
    /// Set paused flag (only in memory, DB is updated separately)
    pub fn set_paused(&mut self, paused: bool) {
        self.paused = paused;
    }

    /// Build ticker for the loop:
    /// 1. Interval of interval_sec
    /// 2. Missed ticks are skipped (no catch-up burst)
    /// 3. Return ticker (first tick fires immediately)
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
    /// Serialize monitor info:
    /// 1. Wrap in {"info": ...}
    /// 2. Serialize pretty (on error -> empty string)
    fn to_json_string(&self) -> String {
        let json = json!({ "info": self });
        serde_json::to_string_pretty(&json).unwrap_or_default()
    }
}

impl MonitorInfo {
    /// Build MonitorInfo from entry:
    /// 1. Copy id, requester, interval, strategy, paused
    /// 2. results = number of history entries
    /// 3. latest = newest result (none if history is empty)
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
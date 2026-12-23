use std::future::Future;
use std::time::Duration;
use chrono::{DateTime, Local, TimeDelta};
use serde::{Deserialize, Serialize};
use serde_json::json;
use uuid::Uuid;
use crate::agent::Agent;
use crate::app_state::AppState;
use crate::errors::{Errors, LogAndReturn};

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct PingResult {
    pub at: DateTime<Local>,
    pub sent: u32,
    pub received: u32,
    pub loss_percent: f32,
    pub avg_rtt_ms: Option<f64>,
    pub errors: Vec<Option<String>>,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
#[serde(rename_all = "lowercase")]
pub enum PortState {
    Open,
    Closed,
    Filtered,
    Unreachable,
    Error(String),
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct TcpResult {
    pub at: DateTime<Local>,
    pub port: u16,
    pub state: PortState,
    pub connect_ms: Option<f64>,
}

#[derive(Serialize, Deserialize, Clone, Debug)]
pub struct HeartbeatResult {
    pub beat: Option<Heartbeat>,
    pub alive: bool
}

#[derive(Serialize, Deserialize, Clone, Debug)]
pub struct Heartbeat {
    pub at: DateTime<Local>,
    pub uptime_sec: Option<u64>,
    pub last_update: Option<DateTime<Local>>,
    pub pending_reboot: bool,
    pub logged_in_user: String,
    pub agent_version: Option<String>
}

#[derive(Serialize, Deserialize, Clone, Debug)]
#[serde(rename_all = "lowercase")]
pub enum CheckResult {
    Icmp(PingResult),
    Tcp(TcpResult),
    Http(HttpResult),
    Heartbeat(HeartbeatResult)
}

#[derive(Serialize, Deserialize, Clone, Debug)]
pub struct HttpResult {
    pub at: DateTime<Local>,
    pub url: String,
    pub status: Option<u16>,
    pub response_ms: Option<f64>,
    pub error: Option<HttpError>,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
#[serde(rename_all = "lowercase")]
pub enum HttpError {
    Timeout,
    Connect,
    Other(String),
}

/// Serialize a value as pretty JSON string:
/// 1. Wrap in {key: ...}
/// 2. Serialize pretty (on error -> empty string)
pub trait JsonString: Serialize {
    fn to_json_string(&self, key: &str) -> String {
        serde_json::to_string_pretty(&json!({ key: self })).unwrap_or_default()
    }
}

impl<T: Serialize> JsonString for T {}

impl HeartbeatResult {
    /// Build heartbeat result from agent state:
    /// 1. Agent has a beat: grace = interval + timeout (fallback 10 s), alive if time since last_beat <= grace
    /// 2. Agent has no beat -> not alive
    /// 3. Not alive -> remove beat from result
    /// 4. Return result
    pub fn from_agent(agent: Agent, timeout: Duration, interval: u64) -> Self {
        let mut beat = agent.beat;
        let alive = if beat.is_some() {
            let last_beat = agent.last_beat.unwrap_or_else(|| Local::now());
            let now = Local::now();

            let since =  now - last_beat;
            let grace = chrono::Duration::from_std(Duration::from_secs(interval) + timeout)
                .unwrap_or(TimeDelta::new(10, 0).unwrap());

            if since > grace {false} else {true}
        }
        else {false};

        if !alive {beat = None}

        HeartbeatResult {beat, alive}
    }
}

const HISTORY_LIMIT: usize = 100;

/// Add a check result to the history of a monitor
pub trait RecordResult {
    fn record_result(self, state: AppState, id: Uuid) -> impl Future<Output = Result<(), Errors>>;
}

impl RecordResult for PingResult {
    /// Record result:
    /// 1. Lock monitor_entries
    /// 2. Entry still exists: remove oldest result if HISTORY_LIMIT (100) is reached
    /// 3. Append result to history
    ///    (entry already removed -> nothing happens, Ok)
    async fn record_result(self, state: AppState, id: Uuid) -> Result<(), Errors> {
        let result = CheckResult::Icmp(self.clone());
        state.db.append_result_to_history(&result, id).await.db_log_and_return(&state.logger)?;

        let mut map = state.monitor_entries.lock()
            .map_err(|e| Errors::Unknown {e: e.to_string()})?;

        if let Some(entry) = map.get_mut(&id) {

            if entry.history.len() >= HISTORY_LIMIT {
                entry.history.pop_front();
            }
            entry.history.push_back(result);
        }

        Ok(())
    }
}

impl RecordResult for TcpResult {
    /// Record result:
    /// 1. Lock monitor_entries
    /// 2. Entry still exists: remove oldest result if HISTORY_LIMIT (100) is reached
    /// 3. Append result to history
    ///    (entry already removed -> nothing happens, Ok)
    async fn record_result(self, state: AppState, id: Uuid) -> Result<(), Errors>{
        let result = CheckResult::Tcp(self.clone());
        state.db.append_result_to_history(&result, id).await.db_log_and_return(&state.logger)?;

        let mut map = state.monitor_entries.lock()
            .map_err(|e| Errors::Unknown {e: e.to_string()})?;

        if let Some(entry) = map.get_mut(&id) {

            if entry.history.len() >= HISTORY_LIMIT {
                entry.history.pop_front();
            }
            entry.history.push_back(result);
        }

        Ok(())
    }
}

impl RecordResult for HttpResult {
    /// Record result:
    /// 1. Lock monitor_entries
    /// 2. Entry still exists: remove oldest result if HISTORY_LIMIT (100) is reached
    /// 3. Append result to history
    ///    (entry already removed -> nothing happens, Ok)
    async fn record_result(self, state: AppState, id: Uuid) -> Result<(), Errors>{
        let result = CheckResult::Http(self.clone());
        state.db.append_result_to_history(&result, id).await.db_log_and_return(&state.logger)?;

        let mut map = state.monitor_entries.lock()
            .map_err(|e| Errors::Unknown {e: e.to_string()})?;

        if let Some(entry) = map.get_mut(&id) {

            if entry.history.len() >= HISTORY_LIMIT {
                entry.history.pop_front();
            }
            entry.history.push_back(result);
        }

        Ok(())
    }
}

impl RecordResult for HeartbeatResult {
    /// Record result:
    /// 1. Lock monitor_entries
    /// 2. Entry still exists: remove oldest result if HISTORY_LIMIT (100) is reached
    /// 3. Append result to history
    ///    (entry already removed -> nothing happens, Ok)
    async fn record_result(self, state: AppState, id: Uuid) -> Result<(), Errors> {
        let result = CheckResult::Heartbeat(self.clone());
        state.db.append_result_to_history(&result, id).await.db_log_and_return(&state.logger)?;

        let mut map = state.monitor_entries.lock()
            .map_err(|e| Errors::Unknown {e: e.to_string()})?;

        if let Some(entry) = map.get_mut(&id) {

            if entry.history.len() >= HISTORY_LIMIT {
                entry.history.pop_front();
            }

            entry.history.push_back(result);
        }

        Ok(())
    }
}
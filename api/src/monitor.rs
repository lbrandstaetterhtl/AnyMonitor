use std::collections::VecDeque;
use std::future::Future;
use std::io::ErrorKind;
use std::net::{IpAddr, Ipv4Addr, SocketAddr};
use std::time::{Duration, Instant};
use chrono::{DateTime, Local, TimeDelta, Utc};
use hmac::{Hmac, KeyInit, Mac};
use serde::{Deserialize, Serialize};
use serde_json::{json};
use sha2::Sha256;
use tokio::net::TcpStream;
use tokio::task::JoinHandle;
use tokio::time::{Interval, MissedTickBehavior};
use tokio_util::sync::CancellationToken;
use uuid::{Uuid};
use helpers::logger::LoggerMode;
use crate::app_state::AppState;
use crate::errors::{Errors, LogAndReturn};

const HISTORY_LIMIT: usize = 100;

pub trait StratToLoop {
    fn run_loop(self, id: Uuid, state: AppState) -> impl Future<Output = Result<(), Errors>> + Send;
}

pub trait RecordResult {
    fn record_result(self, state: AppState, id: Uuid) -> Result<(), Errors>;
}

#[derive(Serialize, Deserialize, Clone, Debug)]
#[serde(rename_all = "lowercase")]
pub enum MonitorStrat {
    Icmp {ip: Ipv4Addr},
    Http { ip: Ipv4Addr, path: String, port: u16, https: bool},
    Tcp { port: u16, ip: Ipv4Addr},
    Heartbeat {mac: String}
}

#[derive(Clone)]
pub struct Agent {
    pub hostname: String,
    pub mac: String,
    pub id: Uuid,
    pub beat: Option<Heartbeat>,
    pub last_beat: Option<DateTime<Local>>
}

#[derive(Serialize, Clone)]
#[serde(rename_all = "lowercase")]
pub struct AgentConfig {
    pub mac: String,
    pub hostname: String,
    pub agent_auth: AgentAuthConfig,
    pub agent_config: MonitorConfig
}

#[derive(Serialize, Clone)]
#[serde(rename_all = "lowercase")]
pub struct AgentAuthConfig {
    pub id: Uuid,
    pub agent_token: String
}

#[derive(Serialize, Clone)]
#[serde(rename_all = "lowercase")]
pub struct MonitorConfig {
    pub interval_sec: u64,
    pub timeout_ms: u64,
    pub logging: bool
}

impl Agent {
    pub fn verify_hmac(&self, hmac_hex: String, timestamp: String, state: &AppState, path: String, ip: IpAddr) -> Result<(), Errors> {
        let Ok(ts) = timestamp.parse::<i64>() else {
            return Err(Errors::UnauthorizedAgent { path, ip });
        };
        if Utc::now().timestamp().abs_diff(ts) > 60 {
            return Err(Errors::UnauthorizedAgent { path, ip });
        }

        let hmac = hex::decode(&hmac_hex).map_err(|_| Errors::UnauthorizedAgent {path: path.clone(), ip })?;

        let k_bytes = self.get_k(state)?;

        let mut mac: Hmac<Sha256> = Hmac::new_from_slice(k_bytes.as_slice())
            .map_err(|e| Errors::Unknown {e: e.to_string() })?;

        mac.update(&self.mac.as_bytes());
        mac.update(timestamp.as_bytes());
        mac.update(path.as_bytes());

        mac.verify_slice(&hmac).map_err(|_| Errors::UnauthorizedAgent {path: path.clone(), ip})?;

        Ok(())
    }

    pub fn get_k(&self, state: &AppState) -> Result<Vec<u8>, Errors> {
        let token_key = match state.config.token_key {
            Some(k) => k,
            None => return Err(Errors::Unknown {e: "no token key in config".to_string()}),
        };

        let mut k: Hmac<Sha256> = Hmac::new_from_slice(token_key.as_slice())
            .map_err(|e| Errors::Unknown {e: e.to_string() })?;

        k.update(self.id.as_bytes());

        Ok(k.finalize().into_bytes().to_vec())
    }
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
pub struct HeartbeatResult {
    pub beat: Option<Heartbeat>,
    pub alive: bool
}

impl HeartbeatResult {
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

impl RecordResult for PingResult {
    fn record_result(self, state: AppState, id: Uuid) -> Result<(), Errors> {
        let mut map = state.monitor_entries.lock()
            .map_err(|e| Errors::Unknown {e: e.to_string()})?;

        if let Some(entry) = map.get_mut(&id) {
            if entry.history.len() >= HISTORY_LIMIT {
                entry.history.pop_front();
            }
            entry.history.push_back(CheckResult::Icmp(self.clone()));
        }

        Ok(())
    }
}

impl RecordResult for TcpResult {
    fn record_result(self, state: AppState, id: Uuid) -> Result<(), Errors>{
        let mut map = state.monitor_entries.lock()
            .map_err(|e| Errors::Unknown {e: e.to_string()})?;

        if let Some(entry) = map.get_mut(&id) {
            if entry.history.len() >= HISTORY_LIMIT {
                entry.history.pop_front();
            }
            entry.history.push_back(CheckResult::Tcp(self.clone()));
        }

        Ok(())
    }
}

impl RecordResult for HttpResult {
    fn record_result(self, state: AppState, id: Uuid) -> Result<(), Errors>{
        let mut map = state.monitor_entries.lock()
            .map_err(|e| Errors::Unknown {e: e.to_string()})?;

        if let Some(entry) = map.get_mut(&id) {
            if entry.history.len() >= HISTORY_LIMIT {
                entry.history.pop_front();
            }
            entry.history.push_back(CheckResult::Http(self.clone()));
        }

        Ok(())
    }
}

impl RecordResult for HeartbeatResult {
    fn record_result(self, state: AppState, id: Uuid) -> Result<(), Errors> {
        let mut map = state.monitor_entries.lock()
            .map_err(|e| Errors::Unknown {e: e.to_string()})?;

        if let Some(entry) = map.get_mut(&id) {
            if entry.history.len() >= HISTORY_LIMIT {
                entry.history.pop_front();
            }

            entry.history.push_back(CheckResult::Heartbeat(self.clone()));
        }

        Ok(())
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

impl JsonString for TcpResult {
    fn to_json_string(&self) -> String {
        let json = json!({ "result": self });
        serde_json::to_string_pretty(&json).unwrap_or_default()
    }
}

impl JsonString for HttpResult {
    fn to_json_string(&self) -> String {
        let json = json!({ "result": self });
        serde_json::to_string_pretty(&json).unwrap_or_default()
    }
}

pub trait JsonString {
    fn to_json_string(&self) -> String;
}

impl JsonString for PingResult {
    fn to_json_string(&self) -> String {
        let json = json!({ "result": self });
        serde_json::to_string_pretty(&json).unwrap_or_default()
    }
}

impl JsonString for HeartbeatResult {
    fn to_json_string(&self) -> String {
        let json = json!({ "result": self });
        serde_json::to_string_pretty(&json).unwrap_or_default()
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

const PING_PER_CHECK: u32 = 3;

pub async fn ping(ip: Ipv4Addr, timeout: Duration) -> Result<Duration, String> {
    let payload = [0u8; 32];

    match tokio::time::timeout(timeout, surge_ping::ping(IpAddr::V4(ip), &payload)).await {
        Ok(Ok((_, rtt))) => Ok(rtt),
        Ok(Err(e)) => Err(e.to_string()),
        Err(_) => Err("timeout".to_string())
    }
}

pub async fn full_icmp_check(ip: Ipv4Addr, timeout: Duration, state: AppState, entry: MonitorEntry) -> PingResult {
    let mut rtts: Vec<Duration> = Vec::new();
    let mut errors: Vec<Option<String>> = Vec::new();

    for _ in 0..PING_PER_CHECK {
        match ping(ip, timeout).await {
            Ok(rtt) => {
                rtts.push(rtt);
                errors.push(None);
            },
            Err(e) => errors.push(Some(e))
        }
    }

    let received = rtts.len() as u32;
    let avg_rtt_ms = if received == 0 {
        None
    }
    else {
        let total: Duration = rtts.iter().sum();
        Some(total.as_secs_f64() * 1000.0 / received as f64)
    };

    let result = PingResult {
        at: Local::now(),
        sent: PING_PER_CHECK,
        received,
        loss_percent: (PING_PER_CHECK - received) as f32 / PING_PER_CHECK as f32 * 100.0,
        avg_rtt_ms,
        errors
    };

    if entry.logging {
        state.logger.monitor_log(&result.to_json_string(), &entry.log_file, LoggerMode::Info);
    }

    result
}

async fn full_tcp_check(ip: Ipv4Addr, port: u16, state: AppState, entry: MonitorEntry, timeout: Duration) -> TcpResult {
    let addr = SocketAddr::new(IpAddr::V4(ip), port);
    let start = Instant::now();

    let port_state = match tokio::time::timeout(timeout, TcpStream::connect(addr)).await {
        Ok(Ok(_)) => PortState::Open,
        Ok(Err(e)) => match e.kind() {
            ErrorKind::ConnectionRefused => PortState::Closed,
            ErrorKind::HostUnreachable | ErrorKind::NetworkUnreachable => PortState::Unreachable,
            ErrorKind::TimedOut => PortState::Filtered,
             _ => PortState::Error(e.to_string())
        },
        Err(_) => PortState::Filtered
    };

    let connect_ms = matches!(port_state, PortState::Open)
        .then(|| start.elapsed().as_secs_f64() * 1000.0);

    let result = TcpResult {
        at: Local::now(),
        port,
        state: port_state,
        connect_ms
    };

    if entry.logging {
        state.logger.monitor_log(&result.to_json_string(), &entry.log_file, LoggerMode::Info);
    }

    result
}

async fn full_http_check(client: &reqwest::Client, ip: Ipv4Addr, port: u16, path: &str, https: bool, state: AppState, entry: MonitorEntry, timeout: Duration) -> HttpResult {
    let scheme = if https { "https" } else { "http" };
    let url = format!("{scheme}://{ip}:{port}{path}");
    let start = Instant::now();

    let (status, error) = match client.get(&url).timeout(timeout).send().await {
        Ok(resp) => (Some(resp.status().as_u16()), None),
        Err(e) if e.is_timeout() => (None, Some(HttpError::Timeout)),
        Err(e) if e.is_connect() => (None, Some(HttpError::Connect)),
        Err(e) => (None, Some(HttpError::Other(e.to_string()))),
    };

    let response_ms = status.map(|_| start.elapsed().as_secs_f64() * 1000.0);

    let result = HttpResult {
        at: Local::now(),
        url,
        status,
        response_ms,
        error
    };

    if entry.logging {
        state.logger.monitor_log(&result.to_json_string(), &entry.log_file, LoggerMode::Info);
    }

    result
}

async fn check_heartbeat(id: Uuid, state: AppState, timeout: Duration, interval: u64, entry: MonitorEntry) -> HeartbeatResult {
    let agent = match state.get_agent_with_id(id) {
        Ok(a) => a,
        Err(e) => {
            let mode = if matches!(e, Errors::Unknown { .. }) { LoggerMode::Error } else { LoggerMode::Warn };
            state.logger.runtime_log(&e.to_string(), mode);
            return HeartbeatResult {beat: None, alive: false }
        }
    };

    let result = HeartbeatResult::from_agent(agent, timeout, interval);

    if entry.logging {
        state.logger.monitor_log(&result.to_json_string(), &entry.log_file, LoggerMode::Info);
    }

    result
}

pub struct Loop {
    pub id: Uuid,
    pub ct: CancellationToken,
    pub handle: JoinHandle<Result<(), Errors>>
}
impl Loop {
    pub async fn icmp_loop(state: &AppState, id: &Uuid, ip: Ipv4Addr) -> Result<(), Errors>{
        let entry = state.get_entry(*id).runtime_log_and_return(&state.logger)?;
        let mut ticker = entry.get_ticker();
        let ct = state.get_loop_ct(*id).runtime_log_and_return(&state.logger)?;

        let timeout = entry.timeout;

        loop {
            tokio::select! {
                _ = ct.cancelled() => return Ok(()),
                _ = ticker.tick() => {
                    let result = full_icmp_check(ip, timeout, state.clone(), entry.clone()).await;

                    result.record_result(state.clone(), *id).runtime_log_and_return(&state.logger)?
                }
            }
        }
    }

    pub async fn tcp_loop(state: &AppState, id: &Uuid, ip: Ipv4Addr, port: u16) -> Result<(), Errors> {
        let entry = state.get_entry(*id).runtime_log_and_return(&state.logger)?;
        let mut ticker = entry.get_ticker();
        let ct = state.get_loop_ct(*id).runtime_log_and_return(&state.logger)?;

        let timeout = entry.timeout;

        loop {
            tokio::select! {
                _ = ct.cancelled() => return Ok(()),
                _ = ticker.tick() => {
                    let result = full_tcp_check(ip, port, state.clone(), entry.clone(), timeout).await;

                    result.record_result(state.clone(), *id).runtime_log_and_return(&state.logger)?
                }
            }
        }
    }

    pub async fn http_loop(state: &AppState, id: &Uuid, ip: Ipv4Addr, port: u16, path: String, https: bool) -> Result<(), Errors> {
        let entry = state.get_entry(*id).runtime_log_and_return(&state.logger)?;
        let mut ticker = entry.get_ticker();
        let ct = state.get_loop_ct(*id).runtime_log_and_return(&state.logger)?;

        let timeout = entry.timeout;

        let client = reqwest::Client::builder()
            .redirect(reqwest::redirect::Policy::none())
            .user_agent("AnyMonitor/0.1")
            .build()
            .map_err(|e| Errors::Unknown { e: e.to_string() })
            .runtime_log_and_return(&state.logger)?;

        loop {
            tokio::select! {
                _ = ct.cancelled() => return Ok(()),
                _ = ticker.tick() => {
                    let result = full_http_check(&client, ip, port, path.as_str(), https, state.clone(), entry.clone(), timeout).await;

                    result.record_result(state.clone(), *id).runtime_log_and_return(&state.logger)?
                }
            }
        }
    }

    pub async fn heartbeat_loop(state: &AppState, id: &Uuid) -> Result<(), Errors> {
        let entry = state.get_entry(*id).runtime_log_and_return(&state.logger)?;
        let mut ticker = entry.get_ticker();
        let ct = state.get_loop_ct(*id).runtime_log_and_return(&state.logger)?;

        let timeout = entry.timeout;

        ticker.tick().await;

        loop {
            tokio::select! {
                _ = ct.cancelled() => return Ok(()),
                _ = ticker.tick() => {
                    let result = check_heartbeat(*id, state.clone(), timeout, entry.interval_sec, entry.clone()).await;

                    result.record_result(state.clone(), *id).runtime_log_and_return(&state.logger)?
                }
            }
        }
    }
}
use std::collections::VecDeque;
use std::future::Future;
use std::net::{IpAddr, Ipv4Addr};
use std::time::Duration;
use axum::http::StatusCode;
use chrono::{DateTime, Utc};
use serde::{Deserialize, Serialize};
use serde_json::json;
use tokio::sync::broadcast;
use tokio::task::JoinHandle;
use tokio::time::MissedTickBehavior;
use tokio_util::sync::CancellationToken;
use uuid::Uuid;
use helpers::logger::LoggerMode;
use crate::app_state::AppState;
use crate::errors::LogAndReturn;

pub trait StratToLoop {
    fn run_loop(self, id: Uuid, state: AppState) -> impl Future<Output = Result<(), StatusCode>> + Send;
}

#[derive(Serialize, Deserialize, Clone, Debug)]
#[serde(rename_all = "lowercase")]
pub enum MonitorStrat {
    Icmp,
    Http { path: String },
    Tcp { port: u16},
    Heartbeat
}

impl StratToLoop for MonitorStrat {
    fn run_loop(self, id: Uuid, state: AppState) -> impl Future<Output = Result<(), StatusCode>> + Send {
        let strat = self.clone();

        async move {
            match strat {
                MonitorStrat::Icmp => Loop::icmp_loop(id, state).await,
                MonitorStrat::Http { path } => Loop::http_loop(id, state, path).await,
                MonitorStrat::Tcp {port} => Loop::tcp_loop(id, state, port).await,
                MonitorStrat::Heartbeat => Loop::heartbeat_loop(id, state).await,
            }
        }
    }
}

#[derive(Clone)]
pub struct MonitorEntry {
    pub ip: Ipv4Addr,
    pub ip_requester: Ipv4Addr,
    pub interval_sec: u64,
    pub history: VecDeque<PingResult>,
    pub events: broadcast::Sender<PingResult>,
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
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct PingResult {
    pub at: DateTime<Utc>,
    pub sent: u32,
    pub received: u32,
    pub loss_percent: f32,
    pub avg_rtt_ms: Option<f64>,
    pub errors: Vec<Option<String>>,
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
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct MonitorInfo {
    pub id: Uuid,
    pub ip: Ipv4Addr,
    pub ip_requester: Ipv4Addr,
    pub interval_sec: u64,
    pub strategy: MonitorStrat,
    pub results: usize,
    pub latest: Option<PingResult>,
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
            ip: entry.ip,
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
        at: Utc::now(),
        sent: PING_PER_CHECK,
        received,
        loss_percent: (PING_PER_CHECK - received) as f32 / PING_PER_CHECK as f32 * 100.0,
        avg_rtt_ms,
        errors
    };

    if entry.logging {
        state.logger.set_mode(LoggerMode::Info);
        state.logger.monitor_log(result.to_json_string().as_str(), &entry.log_file);
    }

    result
}

pub struct Loop {
    pub id: Uuid,
    pub ct: CancellationToken,
    pub handle: JoinHandle<Result<(), StatusCode>>
}
impl Loop {
    pub async fn icmp_loop(id: Uuid, state: AppState) -> Result<(), StatusCode>{
        let (ip, interval, cancel, timeout, entry_copy) = {

            let entry = state.get_entry(id).log_and_return(&state.logger)?;

            let ct = state.get_loop_ct(id).log_and_return(&state.logger)?;

            let timeout = entry.timeout;

            (entry.ip, entry.interval_sec, ct.clone(), timeout, entry.clone())
        };

        let mut ticker = tokio::time::interval(Duration::from_secs(interval));
        ticker.set_missed_tick_behavior(MissedTickBehavior::Skip);

        loop {
            tokio::select! {
            _ = cancel.cancelled() => return Ok(()),
            _ = ticker.tick() => {
                let result = full_icmp_check(ip, timeout, state.clone(), entry_copy.clone()).await;
                state.record_result(id, result);
            }
        }
        }
    }

    pub async fn tcp_loop(id: Uuid, state: AppState, port: u16) -> Result<(), StatusCode> {
        Err(StatusCode::NOT_IMPLEMENTED)
    }

    pub async fn http_loop(id: Uuid, state: AppState, path: String) -> Result<(), StatusCode> {
        Err(StatusCode::NOT_IMPLEMENTED)
    }

    pub async fn heartbeat_loop(id: Uuid, state: AppState) -> Result<(), StatusCode> {
        Err(StatusCode::NOT_IMPLEMENTED)
    }
}
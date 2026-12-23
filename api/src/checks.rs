use std::io::ErrorKind;
use std::net::{IpAddr, Ipv4Addr, SocketAddr};
use std::time::{Duration, Instant};
use chrono::{Local};
use tokio::net::TcpStream;
use uuid::Uuid;
use helpers::logger::LoggerMode;
use crate::app_state::AppState;
use crate::check_results::{HeartbeatResult, HttpError, HttpResult, JsonString, PingResult, PortState, TcpResult};
use crate::errors::Errors;
use crate::monitor::{MonitorEntry};

const PING_PER_CHECK: u32 = 3;

/// Send one ICMP echo:
/// 1. Build 32-byte zero payload
/// 2. Send ping with timeout
/// 3. Return rtt / error string / "timeout"
pub async fn ping(ip: Ipv4Addr, timeout: Duration) -> Result<Duration, String> {
    let payload = [0u8; 32];

    match tokio::time::timeout(timeout, surge_ping::ping(IpAddr::V4(ip), &payload)).await {
        Ok(Ok((_, rtt))) => Ok(rtt),
        Ok(Err(e)) => Err(e.to_string()),
        Err(_) => Err("timeout".to_string())
    }
}

/// Full ICMP check:
/// 1. Ping PING_PER_CHECK (3) times: success -> save rtt + None, error -> Some(error)
/// 2. received = number of successful pings
/// 3. Average rtt (no success -> None)
/// 4. Calculate loss in percent
/// 5. Build PingResult
/// 6. If logging: write result to monitor log
/// 7. Return result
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
        state.logger.monitor_log(&result.to_json_string("result"), &entry.log_file, LoggerMode::Info);
    }

    result
}

/// Full TCP check:
/// 1. Start timer
/// 2. Connect with timeout:
///    ok -> Open, refused -> Closed, host/network unreachable -> Unreachable,
///    TimedOut or timeout -> Filtered, other -> Error
/// 3. connect_ms only if Open
/// 4. Build TcpResult
/// 5. If logging: write result to monitor log
/// 6. Return result
pub async fn full_tcp_check(ip: Ipv4Addr, port: u16, state: AppState, entry: MonitorEntry, timeout: Duration) -> TcpResult {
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
        state.logger.monitor_log(&result.to_json_string("result"), &entry.log_file, LoggerMode::Info);
    }

    result
}

/// Full HTTP check:
/// 1. Build url "<scheme>://<ip>:<port><path>"
/// 2. Start timer, send GET with timeout (redirects are not followed, see client in http_loop)
/// 3. Response -> status code (every code, also 4xx/5xx); error -> Timeout / Connect / Other
/// 4. response_ms only if a status was received
/// 5. Build HttpResult
/// 6. If logging: write result to monitor log
/// 7. Return result
pub async fn full_http_check(client: &reqwest::Client, ip: Ipv4Addr, port: u16, path: &str, https: bool, state: AppState, entry: MonitorEntry, timeout: Duration) -> HttpResult {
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
        state.logger.monitor_log(&result.to_json_string("result"), &entry.log_file, LoggerMode::Info);
    }

    result
}

/// Heartbeat check:
/// 1. Get agent (none -> runtime log, return not alive)
/// 2. Evaluate agent beat (HeartbeatResult::from_agent)
/// 3. If logging: write result to monitor log
/// 4. Return result
pub async fn check_heartbeat(id: Uuid, state: AppState, timeout: Duration, interval: u64, entry: MonitorEntry) -> HeartbeatResult {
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
        state.logger.monitor_log(&result.to_json_string("result"), &entry.log_file, LoggerMode::Info);
    }

    result
}
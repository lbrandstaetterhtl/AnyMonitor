use crate::app_state::AppState;
use crate::monitor::{ Heartbeat, MonitorInfo, MonitorStrat};
use crate::requests::{AgentReq, CheckReq, HeartBeatReq, MonitorReq};
use axum::extract::{ConnectInfo, Path, State};
use axum::http::{header, HeaderMap};
use axum::routing::{delete, get, post};
use axum::{Json, Router};
use helpers::logger::{LoggerMode};
use serde_json::{json, Value};
use std::net::{IpAddr, SocketAddr};
use std::time::Duration;
use sysinfo::ProcessesToUpdate;
use uuid::Uuid;
use subtle::ConstantTimeEq;

async fn root(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>) -> Json<Value> {
     state.logger.runtime_log(format!("/ was called from {}", addr.ip()).as_str(), LoggerMode::Info);
    Json(json!({ "message": "OK" }))
}

pub fn get_router() -> Router<AppState> {
    let monitor_routes = Router::new()
        .route("/start", post(monitor))
        .route("/stop/{id}", delete(stop_monitor))
        .route("/history/{id}", get(get_entry_history))
        .route("/info/{id}", get(get_entry_info))
        .route("/info/all", get(get_all_entries))
        .route("/pause/{id}", post(pause_loop))
        .route("/resume/{id}", post(resume_loop))
        .route("/log/{id}", get(get_entry_log_file));

    let agent_routes = Router::new()
        .route("/heartbeat", post(record_heartbeat))
        .route("/register", post(register_agent))
        .route("/delete/{id}", delete(delete_agent))
        .route("/config/{id}", get(get_agent_config));

    Router::new()
        .route("/", get(root))
        .route("/status", get(status))
        .nest("/monitor", monitor_routes)
        .route("/ui", get(ui))
        .nest("/agent", agent_routes)
}

async fn status(State(state): State<AppState>, headers: HeaderMap, ConnectInfo(addr): ConnectInfo<SocketAddr>) -> Result<Json<Value>, Errors> {
    require_key(headers, state.clone(), addr, "/status".to_string()).runtime_log_and_return(&state.logger)?;

    let uptime_sec = state.started_at.elapsed().as_secs();
    state.logger.runtime_log(&format!("/status was called from {}", addr.ip()), LoggerMode::Info);

    let mut sys = state.system.lock().map_err(|e| Errors::Unknown {e: e.to_string()})
        .runtime_log_and_return(&state.logger)?;

    sys.refresh_memory();
    sys.refresh_cpu_usage();

    let process = match sysinfo::get_current_pid() {
        Ok(pid) => {
            sys.refresh_processes(ProcessesToUpdate::Some(&[pid]), true);
            sys.process(pid).map(|p| ProcessInfo {
                pid: pid.as_u32(),
                name: p.name().to_string_lossy().into_owned(),
                memory_mb: to_mb(p.memory()),
                cpu_usage_percent: p.cpu_usage() / sys.cpus().len().max(1) as f32,
            })
        }
        Err(_) => None,
    };

    let message = match &process {
        Some(p) => format!(
            "status: uptime={}s memory={}MB cpu={:.1}%",
            uptime_sec, p.memory_mb, p.cpu_usage_percent
        ),
        None => format!("status: uptime={}s, process info unavailable", uptime_sec),
    };

    state.logger.runtime_log(&message, LoggerMode::Info);

    let loop_count = state.running_loops.lock()
        .map_err(|e| Errors::Unknown {e: e.to_string()})
        .runtime_log_and_return(&state.logger)?.len();

    let registered_agents = state.agents.lock()
        .map_err(|e| Errors::Unknown {e: e.to_string()})
        .runtime_log_and_return(&state.logger)?.len();

    let monitor_entries_count = state.monitor_entries.lock()
        .map_err(|e| Errors::Unknown {e: e.to_string()})
        .runtime_log_and_return(&state.logger)?.len();

    let resp = StatusResponse {
        uptime_sec,
        process,
        running_loops: loop_count,
        registered_agents,
        monitor_entries: monitor_entries_count,
    };

    Ok(Json(json!(resp)))
}

async fn monitor(State(state): State<AppState>, headers: HeaderMap, ConnectInfo(addr): ConnectInfo<SocketAddr>, Json(req): Json<MonitorReq>) -> Result<Json<Value>, Errors> {
    require_key(headers, state.clone(), addr, "/monitor/start".to_string()).runtime_log_and_return(&state.logger)?;

    state.logger.runtime_log(&format!("/monitor/start was called from {}", addr.ip()), LoggerMode::Info);

    req.check_req().runtime_log_and_return(&state.logger)?;

    let logging = req.logging;
    let strat = req.strategy;
    let interval = req.interval_sec;
    let timeout = Duration::from_millis(req.timeout_ms);

    let requester_ipv4 = match addr.ip() {
        IpAddr::V4(ip) => ip,
        IpAddr::V6(_) => return Err(Errors::InvalidDataGiven)
    };

    let id = state.start_monitor(requester_ipv4, interval, timeout, logging, strat).await
        .runtime_log_and_return(&state.logger)?;

    state.logger.runtime_log(&format!("monitor with id '{}' started successfully", id), LoggerMode::Info);

    Ok(Json(json!({"message": "monitor started successfully", "id": id})))
}

async fn get_entry_history(State(state): State<AppState>, headers: HeaderMap, ConnectInfo(addr): ConnectInfo<SocketAddr>, Path(id): Path<Uuid>) -> Result<Json<Value>, Errors> {
    require_key(headers, state.clone(), addr, format!("/monitor/history/{}", id)).runtime_log_and_return(&state.logger)?;

    state.logger.runtime_log(&format!("/monitor/history/{} was called from {}", id, addr.ip()), LoggerMode::Info);

    let entry = state.get_entry(id).runtime_log_and_return(&state.logger)?;

    Ok(Json(json!({"history": entry.history})))
}

async fn get_entry_info(State(state): State<AppState>, headers: HeaderMap, ConnectInfo(addr): ConnectInfo<SocketAddr>, Path(id): Path<Uuid>) -> Result<Json<Value>, Errors>{
    require_key(headers, state.clone(), addr, format!("/monitor/info/{}", id)).runtime_log_and_return(&state.logger)?;

    state.logger.runtime_log(&format!("/monitor/info/{} was called from {}", id, addr.ip()), LoggerMode::Info);

    let entry = state.get_entry(id).runtime_log_and_return(&state.logger)?;

    let info = MonitorInfo::from_entry(id, &entry);

    Ok(Json(json!({"info": info})))
}

fn to_mb(bytes: u64) -> f64 {
    let mb = bytes as f64 / 1024.0 / 1024.0;
    (mb * 10.0).round() / 10.0
}

fn require_key(headers: HeaderMap, state: AppState, addr: SocketAddr, path: String) -> Result<(), Errors> {
    let key = headers.get("x-api-key")
        .and_then(|v| v.to_str().ok())
        .unwrap_or_else(|| "");

    if key.is_empty() {
        return Err(Errors::NoApiKey {ip: addr.ip(), path})
    }

    let given = AppState::hash_token(key);
    let real = AppState::hash_token(state.config.api_key.as_str());

    if !bool::from(given.ct_eq(&real)) {
        return Err(Errors::InvalidApiKey {ip: addr.ip(), path})
    }

    Ok(())
}

fn require_agent_token(headers: HeaderMap, state: AppState, addr: SocketAddr, path: String, id: Uuid) -> Result<(), Errors> {
    let given_hmac = headers.get("x-hmac")
        .and_then(|v| v.to_str().ok())
        .unwrap_or_else(|| "");

    let timestamp = headers.get("x-timestamp")
        .and_then(|v| v.to_str().ok())
        .unwrap_or_else(|| "");

    if given_hmac.is_empty() || timestamp.is_empty() {
        return Err(Errors::UnauthorizedAgent {ip: addr.ip(), path})
    }

    let agent = state.get_agent_with_id(id)?;

    agent.verify_hmac(given_hmac.to_string(), timestamp.to_string(), &state, path, addr.ip())
}

use crate::errors::{Errors, LogAndReturn};
use axum::response::{Html, IntoResponse};
use chrono::{Local};
use crate::responses::{ProcessInfo, StatusResponse};

async fn ui(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>) -> Result<Html<&'static str>, Errors> {
    state.logger.runtime_log(&format!("/ui was called from {}", addr.ip()), LoggerMode::Info);
    Ok(Html(include_str!("static/index.html")))
}

async fn stop_monitor(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>, headers: HeaderMap, Path(id): Path<Uuid>) -> Result<Json<Value>, Errors> {
    require_key(headers, state.clone(), addr, format!("/monitor/stop/{}", id))
        .runtime_log_and_return(&state.logger)?;

    state.logger.runtime_log(format!("/monitor/stop/{} was called from {}", id, addr.ip()).as_str(), LoggerMode::Info);

    state.stop_monitor(id).await.runtime_log_and_return(&state.logger)?;

    state.logger.runtime_log(format!("monitor with id {} successfully stopped", id).as_str(), LoggerMode::Info);
    Ok(Json(json!({"message": "monitor successfully stopped"})))
}

async fn get_all_entries(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>, headers: HeaderMap) -> Result<Json<Value>, Errors> {
    require_key(headers, state.clone(), addr, "/monitor/info/all".to_string())
        .runtime_log_and_return(&state.logger)?;

    state.logger.runtime_log(&format!("/monitor/info/all was called from {}", addr.ip()), LoggerMode::Info);

    let mut infos: Vec<MonitorInfo> = Vec::new();

    let map = state.monitor_entries.lock()
        .map_err(|e| Errors::Unknown {e: e.to_string()})
        .runtime_log_and_return(&state.logger)?.clone();

    for (id, entry) in map {
        let info = MonitorInfo::from_entry(id, &entry);
        infos.push(info);
    }

    Ok(Json(json!({"infos": infos})))
}

async fn pause_loop(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>, headers: HeaderMap, Path(id): Path<Uuid>) -> Result<Json<Value>, Errors> {
    require_key(headers, state.clone(), addr, format!("/monitor/pause/{}", id))
        .runtime_log_and_return(&state.logger)?;

    state.logger.runtime_log(&format!("/monitor/pause/{} was called from {}", id, addr.ip()), LoggerMode::Info);

    state.pause_monitor(id).await.runtime_log_and_return(&state.logger)?;

    Ok(Json(json!({"message": "loop paused successfully"})))
}

async fn resume_loop(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>, headers: HeaderMap, Path(id): Path<Uuid>) -> Result<Json<Value>, Errors> {
    require_key(headers, state.clone(), addr, format!("/monitor/resume/{}", id))
        .runtime_log_and_return(&state.logger)?;

    state.logger.runtime_log(&format!("/monitor/resume/{} was called from {}", id, addr.ip()), LoggerMode::Info);

    state.resume_monitor(id).await.runtime_log_and_return(&state.logger)?;

    Ok(Json(json!({"message": "loop resumed successfully"})))
}

async fn get_entry_log_file(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>, headers: HeaderMap, Path(id): Path<Uuid>) -> Result<impl IntoResponse, Errors> {
    require_key(headers, state.clone(), addr, format!("/monitor/log/{}", id))
        .runtime_log_and_return(&state.logger)?;

    state.logger.runtime_log(&format!("/monitor/log/{} was called from {}", id, addr.ip()), LoggerMode::Info);

    let path = state.get_log_file(id).runtime_log_and_return(&state.logger)?;

    let content = tokio::fs::read_to_string(&path).await.map_err(|e| match e.kind() {
        std::io::ErrorKind::NotFound => { Errors::LogFileNotFound {id} },
        _ => Errors::Unknown {e: e.to_string()},
    }).runtime_log_and_return(&state.logger)?;

    Ok(([(header::CONTENT_TYPE, "text/plain; charset=utf-8")], content))
}

async fn record_heartbeat(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>, headers: HeaderMap, Json(req): Json<HeartBeatReq>) -> Result<Json<Value>, Errors> {
    let id = req.id;
    require_agent_token(headers.clone(), state.clone(), addr, "/agent/heartbeat".to_string(), id)
        .runtime_log_and_return(&state.logger)?;

    state.logger.runtime_log(&format!("/agent/heartbeat was called from {}", addr.ip()), LoggerMode::Info);

    req.check_req().runtime_log_and_return(&state.logger)?;

    let entry = state.get_entry(id).runtime_log_and_return(&state.logger)?;
    let given_mac = AppState::normalize_mac(req.mac.as_str());
    match entry.strategy {
        MonitorStrat::Heartbeat {mac} => {
            if mac != given_mac {
                state.logger.runtime_log(&format!("mac is not equal to agent | requester: {}, agent: {}", given_mac, mac), LoggerMode::Warn);
                return Err(Errors::HeartbeatRejected {specification: "your mac is not equal to the saved mac".to_string()});
            }
        },
        _ => {
            return Err(Errors::InvalidDataGiven)
        }
    }

    if entry.paused {
        state.logger.runtime_log(&format!("entry with id '{}' is paused | heartbeat was rejected", id), LoggerMode::Warn);
        return Err(Errors::HeartbeatRejected {specification: "loop is paused".to_string()});
    }

    let agent_version = req.agent_version;
    let uptime = req.uptime;
    let last_update = req.last_update;
    let logged_in_user = if !req.logged_in_user.is_empty() {req.logged_in_user} else {"N/A".to_string()};
    let pending_reboot = req.pending_reboot;

    let beat = Heartbeat {
        at: Local::now(),
        uptime_sec: Some(uptime),
        agent_version: Some(agent_version),
        last_update: Some(last_update),
        logged_in_user,
        pending_reboot
    };

    let mut agents = state.agents.lock()
        .map_err(|e| Errors::Unknown {e: e.to_string()})
        .runtime_log_and_return(&state.logger)?;

    let agent = agents.iter_mut().find(|a| a.id == id)
        .ok_or(Errors::AgentNotFound {id})
        .runtime_log_and_return(&state.logger)?;

    agent.last_beat = Some(Local::now());
    agent.beat = Some(beat);

    Ok(Json(json!({"message": "successfully received heartbeat", "received": true})))
}

async fn register_agent(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>, headers: HeaderMap, Json(req): Json<AgentReq>) -> Result<Json<Value>, Errors> {
    require_key(headers.clone(), state.clone(), addr, "/agent/register".to_string())
        .runtime_log_and_return(&state.logger)?;

    state.logger.runtime_log(&format!("/agent/register was called from {}", addr.ip()), LoggerMode::Info);

    req.check_req().runtime_log_and_return(&state.logger)?;

    let hostname = req.hostname;

    let mac = AppState::normalize_mac(req.mac.as_str());

    let id = state.register_agent(hostname, mac).await.runtime_log_and_return(&state.logger)?;

    let agent = state.get_agent_with_id(id)
        .runtime_log_and_return(&state.logger)?;

    let k = agent.get_k(&state).runtime_log_and_return(&state.logger)?;

    Ok(Json(json!({"message": "agent registered successfully", "id": id, "agent_token": hex::encode(k)})))
}

async fn delete_agent(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>, headers: HeaderMap, Path(id): Path<Uuid>) -> Result<Json<Value>, Errors> {
    require_key(headers, state.clone(), addr, format!("/agent/delete/{}", id))
        .runtime_log_and_return(&state.logger)?;

    state.logger.runtime_log(&format!("/agent/delete/{id} was called from {}", addr.ip()), LoggerMode::Info);

    state.delete_agent(id).await.runtime_log_and_return(&state.logger)?;

    state.logger.runtime_log(&format!("Successfully deleted agent with id {}", id), LoggerMode::Info);

    Ok(Json(json!({"message": "successfully deleted agent"})))
}

async fn get_agent_config(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>, headers: HeaderMap, Path(id): Path<Uuid>) -> Result<Json<Value>, Errors> {
    require_agent_token(headers, state.clone(), addr, format!("/agent/config/{}", id), id)
        .runtime_log_and_return(&state.logger)?;

    state.logger.runtime_log(&format!("/agent/config/{} was called from {}", id, addr.ip()), LoggerMode::Info);

    let config = state.build_agent_config(&id).runtime_log_and_return(&state.logger)?;

    Ok(Json(json!({"config": config})))
}
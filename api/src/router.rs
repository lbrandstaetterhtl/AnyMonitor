use crate::app_state::AppState;
use crate::monitor::{ MonitorInfo, MonitorStrat};
use crate::requests::{AgentReq, AgentUpdateReq, CheckReq, ClientReq, ClientUpdateReq, HeartBeatReq, MonitorReq};
use axum::extract::{ConnectInfo, OriginalUri, Path, Request, State};
use axum::http::{header, HeaderMap, Method};
use axum::routing::{delete, get, post};
use axum::{Json, Router};
use helpers::logger::{LoggerMode};
use serde_json::{json, Value};
use std::net::{IpAddr, SocketAddr};
use std::time::{Duration, Instant};
use axum::middleware::Next;
use sysinfo::ProcessesToUpdate;
use uuid::Uuid;
use subtle::ConstantTimeEq;
use crate::errors::{Errors, LogAndReturn};
use axum::response::{Html, IntoResponse, Response};
use chrono::{Local};
use helpers::config::Config;
use crate::check_results::Heartbeat;
use crate::client::Client;
use crate::responses::{ProcessInfo, StatusResponse};

/// Health check without auth:
/// 1. Return {"message": "OK"}
async fn root(State(_): State<AppState>, ConnectInfo(_): ConnectInfo<SocketAddr>) -> Json<Value> {
    Json(json!({ "message": "OK" }))
}

/// Build router:
/// 1. Monitor routes under /monitor
/// 2. Agent routes under /agent
/// 3. Client routes under /client
/// 4. Add /, /status, /ui
///    (state and access-log middleware are added in main)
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
        .route("/update", post(update_agent))
        .route("/info/{id}", get(get_agent_info));

    let client_routes = Router::new()
        .route("/register", post(register_client))
        .route("/info/{id}", get(get_client_info))
        .route("/update", post(update_client))
        .route("/delete/{id}", delete(delete_client));

    Router::new()
        .route("/", get(root))
        .route("/status", get(status))
        .nest("/monitor", monitor_routes)
        .route("/ui", get(ui))
        .nest("/agent", agent_routes)
        .nest("/client", client_routes)
}

/// GET /status:
/// 1. Extract client id from headers
/// 2. Check api key
/// 3. Calculate uptime
/// 4. Lock system, refresh memory + cpu
/// 5. Refresh own process -> pid, name, memory in MB, cpu % divided by core count
/// 6. Log status
/// 7. Count running loops, agents, monitor entries
/// 8. Return StatusResponse
async fn status(State(state): State<AppState>, headers: HeaderMap, ConnectInfo(addr): ConnectInfo<SocketAddr>, method: Method, OriginalUri(uri): OriginalUri) -> Result<Json<Value>, Errors> {
    let client_id = extract_client_id_from_headers(&headers, addr, uri.path().to_string()).runtime_log_and_return(&state.logger)?;

    require_token(&headers, &state, addr, uri.path(), client_id, method.as_str().to_string(), Signature::Client)
        .runtime_log_and_return(&state.logger)?;

    let uptime_sec = state.started_at.elapsed().as_secs();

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

    let running_loops = state.running_loops.lock()
        .map_err(|e| Errors::Unknown {e: e.to_string()})
        .runtime_log_and_return(&state.logger)?
        .len();

    let registered_agents = state.agents.lock()
        .map_err(|e| Errors::Unknown {e: e.to_string()})
        .runtime_log_and_return(&state.logger)?
        .len();

    let monitor_entries = state.monitor_entries.lock()
        .map_err(|e| Errors::Unknown {e: e.to_string()})
        .runtime_log_and_return(&state.logger)?
        .len();

    let registered_clients = state.clients.lock()
        .map_err(|e| Errors::Unknown {e: e.to_string()})
        .runtime_log_and_return(&state.logger)?
        .len();

    let resp = StatusResponse {
        uptime_sec,
        process,
        running_loops,
        registered_agents,
        monitor_entries,
        registered_clients
    };

    Ok(Json(json!(resp)))
}

/// POST /monitor/start:
/// 1. Extract client id from headers
/// 2. Check api key
/// 3. Validate request
/// 4. Requester ip must be IPv4 (IPv6 -> InvalidDataGiven)
/// 5. Start monitor
/// 6. Log start
/// 7. Return id
async fn monitor(State(state): State<AppState>, headers: HeaderMap, ConnectInfo(addr): ConnectInfo<SocketAddr>, method: Method, OriginalUri(uri): OriginalUri, Json(req): Json<MonitorReq>) -> Result<Json<Value>, Errors> {
    let client_id = extract_client_id_from_headers(&headers, addr, uri.path().to_string()).runtime_log_and_return(&state.logger)?;

    require_token(&headers, &state, addr, uri.path(), client_id, method.as_str().to_string(), Signature::Client)
        .runtime_log_and_return(&state.logger)?;

    req.check_req().runtime_log_and_return(&state.logger)?;

    let logging = req.logging;
    let strat = req.strategy;
    let interval = req.interval_sec;
    let timeout = Duration::from_millis(req.timeout_ms);

    let requester_ipv4 = match addr.ip() {
        IpAddr::V4(ip) => ip,
        IpAddr::V6(_) => return Err(Errors::InvalidIpFormat)
    };

    let id = state.start_monitor(requester_ipv4, interval, timeout, logging, strat).await
        .runtime_log_and_return(&state.logger)?;

    state.logger.runtime_log(&format!("monitor with id '{}' started successfully", id), LoggerMode::Info);

    Ok(Json(json!({"message": "monitor started successfully", "id": id})))
}

/// GET /monitor/history/{id}:
/// 1. Extract client id from headers
/// 2. Check api key
/// 3. Get entry (none -> EntryNotFound)
/// 4. Return {"history": [...]}
async fn get_entry_history(State(state): State<AppState>, headers: HeaderMap, ConnectInfo(addr): ConnectInfo<SocketAddr>, method: Method, OriginalUri(uri): OriginalUri, Path(id): Path<Uuid>) -> Result<Json<Value>, Errors> {
    let client_id = extract_client_id_from_headers(&headers, addr, uri.path().to_string()).runtime_log_and_return(&state.logger)?;

    require_token(&headers, &state, addr, uri.path(), client_id, method.as_str().to_string(), Signature::Client)
        .runtime_log_and_return(&state.logger)?;

    let entry = state.get_entry(id).runtime_log_and_return(&state.logger)?;

    Ok(Json(json!({"history": entry.history})))
}

/// GET /monitor/info/{id}:
/// 1. Extract client id from headers
/// 2. Check api key
/// 3. Get entry (none -> EntryNotFound)
/// 4. Build MonitorInfo
/// 5. Return {"info": ...}
async fn get_entry_info(State(state): State<AppState>, headers: HeaderMap, ConnectInfo(addr): ConnectInfo<SocketAddr>, method: Method, OriginalUri(uri): OriginalUri, Path(id): Path<Uuid>) -> Result<Json<Value>, Errors>{
    let client_id = extract_client_id_from_headers(&headers, addr, uri.path().to_string()).runtime_log_and_return(&state.logger)?;

    require_token(&headers, &state, addr, uri.path(), client_id, method.as_str().to_string(), Signature::Client)
        .runtime_log_and_return(&state.logger)?;

    let entry = state.get_entry(id).runtime_log_and_return(&state.logger)?;

    let info = MonitorInfo::from_entry(id, &entry);

    Ok(Json(json!({"info": info})))
}

/// Convert bytes to MB, rounded to 1 decimal
fn to_mb(bytes: u64) -> f64 {
    let mb = bytes as f64 / 1024.0 / 1024.0;
    (mb * 10.0).round() / 10.0
}

enum Signature {
    Agent,
    Client
}

/// Check signature:
/// 1. Read x-hmac and x-timestamp headers
/// 2. One of them missing -> UnauthorizedClient / UnauthorizedAgent
/// 3. Get client / agent by id (none -> ClientNotFound) / (none -> AgentNotFound)
/// 4. Verify hmac (client.verify_hmac) / (agent.verify_hmac)
fn require_token(headers: &HeaderMap, state: &AppState, addr: SocketAddr, path: &str, id: Uuid, method: String, signature: Signature) -> Result<(), Errors> {
    let given_hmac = headers.get("x-hmac")
        .and_then(|v| v.to_str().ok())
        .unwrap_or_else(|| "");

    let timestamp = headers.get("x-timestamp")
        .and_then(|v| v.to_str().ok())
        .unwrap_or_else(|| "");

    if given_hmac.is_empty() || timestamp.is_empty() {
        return Err(Errors::InvalidSignature {ip: addr.ip(), path: path.to_string()})
    }

    match signature {
        Signature::Agent => {
            let agent = state.get_agent_with_id(id)?;

            agent.verify_hmac(given_hmac.to_string(), timestamp.to_string(), &state, path.to_string(), addr.ip(), method)
        },
        Signature::Client => {
            let client = state.get_client_with_id(id)?;

            client.verify_hmac(given_hmac.to_string(), timestamp.to_string(), &state, path.to_string(), addr.ip(), method)
        }
    }
}

fn require_api_key(headers: &HeaderMap, state: &AppState, addr: SocketAddr, path: &str) -> Result<(), Errors> {
    let given = headers.get("x-api-key").and_then(|v| v.to_str().ok()).unwrap_or("");

    if given.is_empty() {
        return Err(Errors::NoApiKey { ip: addr.ip(), path: path.to_string() });
    }

    let given_key = Config::hash_token(given);

    let key = state.config.api_key.clone();

    if !bool::from(given_key.ct_eq(&key)) {
        return Err(Errors::InvalidApiKey {ip: addr.ip(), path: path.to_string() });
    }

    Ok(())
}

/// Check client auth:
/// 1. x-api-key header present -> only check api key
/// 2. Otherwise -> client signature (x-client-id, x-timestamp, x-hmac)
fn require_client_auth(headers: &HeaderMap, state: &AppState, addr: SocketAddr, method: &Method, path: &str) -> Result<(), Errors> {
    if headers.contains_key("x-api-key") {
        return require_api_key(&headers, &state, addr, path);
    }

    let client_id = headers.get("x-client-id")
        .and_then(|v| v.to_str().ok())
        .and_then(|s| Uuid::parse_str(s).ok())
        .ok_or(Errors::InvalidSignature { ip: addr.ip(), path: path.to_string() })?;

    require_token(&headers, &state, addr, path, client_id, method.as_str().to_string(), Signature::Client)
}

/// Check that a signed client only accesses itself:
/// 1. No x-client-id header (api key auth) -> every id allowed
/// 2. x-client-id not a UUID -> InvalidSignature
/// 3. x-client-id != target id -> Forbidden
fn require_same_client(headers: &HeaderMap, addr: SocketAddr, path: &str, target: Uuid) -> Result<(), Errors> {
    let Some(given_str) = headers.get("x-client-id").and_then(|v| v.to_str().ok()) else {
        return Ok(());
    };

    let given = Uuid::parse_str(given_str)
        .map_err(|_| Errors::InvalidSignature { ip: addr.ip(), path: path.to_string() })?;

    if given != target {
        return Err(Errors::Forbidden { ip: addr.ip(), path: path.to_string(), given, target });
    }

    Ok(())
}

/// GET /ui:
/// 1. Return index.html (embedded at compile time via include_str!, no auth)
async fn ui(State(_): State<AppState>, ConnectInfo(_): ConnectInfo<SocketAddr>) -> Result<Html<&'static str>, Errors> {
    Ok(Html(include_str!("static/index.html")))
}

/// DELETE /monitor/stop/{id}:
/// 1. Extract client id from headers
/// 2. Check api key
/// 3. Stop and delete monitor
/// 4. Log stop
/// 5. Return message
async fn stop_monitor(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>, method: Method, OriginalUri(uri): OriginalUri, headers: HeaderMap, Path(id): Path<Uuid>) -> Result<Json<Value>, Errors> {
    let client_id = extract_client_id_from_headers(&headers, addr, uri.path().to_string()).runtime_log_and_return(&state.logger)?;

    require_token(&headers, &state, addr, uri.path(), client_id, method.as_str().to_string(), Signature::Client)
        .runtime_log_and_return(&state.logger)?;

    state.stop_monitor(id).await.runtime_log_and_return(&state.logger)?;

    state.logger.runtime_log(format!("monitor with id '{}' successfully stopped", id).as_str(), LoggerMode::Info);
    Ok(Json(json!({"message": "monitor successfully stopped"})))
}

/// GET /monitor/info/all:
/// 1. Extract client id from headers
/// 2. Check api key
/// 3. Lock monitor_entries and clone map
/// 4. Build MonitorInfo for each entry
/// 5. Return {"infos": [...]}
async fn get_all_entries(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>, method: Method, OriginalUri(uri): OriginalUri, headers: HeaderMap) -> Result<Json<Value>, Errors> {
    let client_id = extract_client_id_from_headers(&headers, addr, uri.path().to_string()).runtime_log_and_return(&state.logger)?;

    require_token(&headers, &state, addr, uri.path(), client_id, method.as_str().to_string(), Signature::Client)
        .runtime_log_and_return(&state.logger)?;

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

/// POST /monitor/pause/{id}:
/// 1. Extract client id from headers
/// 2. Check api key
/// 3. Pause monitor
/// 4. Return message
async fn pause_loop(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>, method: Method, OriginalUri(uri): OriginalUri, headers: HeaderMap, Path(id): Path<Uuid>) -> Result<Json<Value>, Errors> {
    let client_id = extract_client_id_from_headers(&headers, addr, uri.path().to_string()).runtime_log_and_return(&state.logger)?;

    require_token(&headers, &state, addr, uri.path(), client_id, method.as_str().to_string(), Signature::Client)
        .runtime_log_and_return(&state.logger)?;

    state.pause_monitor(id).await.runtime_log_and_return(&state.logger)?;

    Ok(Json(json!({"message": "loop paused successfully"})))
}

/// POST /monitor/resume/{id}:
/// 1. Extract client id from headers
/// 2. Check api key
/// 3. Resume monitor
/// 4. Return message
async fn resume_loop(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>, method: Method, OriginalUri(uri): OriginalUri, headers: HeaderMap, Path(id): Path<Uuid>) -> Result<Json<Value>, Errors> {
    let client_id = extract_client_id_from_headers(&headers, addr, uri.path().to_string()).runtime_log_and_return(&state.logger)?;

    require_token(&headers, &state, addr, uri.path(), client_id, method.as_str().to_string(), Signature::Client)
        .runtime_log_and_return(&state.logger)?;

    state.resume_monitor(id).await.runtime_log_and_return(&state.logger)?;

    Ok(Json(json!({"message": "loop resumed successfully"})))
}

/// GET /monitor/log/{id}:
/// 1. Extract client id from headers
/// 2. Check api key
/// 2. Get log file path (no entry -> EntryNotFound)
/// 3. Read file (not found -> LogFileNotFound, other error -> Unknown)
/// 4. Return content as text/plain
async fn get_entry_log_file(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>, method: Method, OriginalUri(uri): OriginalUri, headers: HeaderMap, Path(id): Path<Uuid>) -> Result<impl IntoResponse, Errors> {
    let client_id = extract_client_id_from_headers(&headers, addr, uri.path().to_string()).runtime_log_and_return(&state.logger)?;

    require_token(&headers, &state, addr, uri.path(), client_id, method.as_str().to_string(), Signature::Client)
        .runtime_log_and_return(&state.logger)?;

    let path = state.get_log_file(id).runtime_log_and_return(&state.logger)?;

    let content = tokio::fs::read_to_string(&path).await.map_err(|e| match e.kind() {
        std::io::ErrorKind::NotFound => { Errors::LogFileNotFound {id} },
        _ => Errors::Unknown {e: e.to_string()},
    }).runtime_log_and_return(&state.logger)?;

    Ok(([(header::CONTENT_TYPE, "text/plain; charset=utf-8")], content))
}

/// POST /agent/heartbeat:
/// 1. Take id from body (body is parsed before auth)
/// 2. Check signature for this id
/// 3. Validate request
/// 4. Get entry (none -> EntryNotFound)
/// 5. Strategy must be heartbeat (else -> InvalidDataGiven), mac must match (else -> HeartbeatRejected)
/// 6. Entry paused -> HeartbeatRejected
/// 7. Build Heartbeat (empty user -> "N/A")
/// 8. Lock agents, find agent (none -> AgentNotFound), set last_beat + beat
/// 9. Return message
async fn record_heartbeat(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>, method: Method, OriginalUri(uri): OriginalUri, headers: HeaderMap, Json(req): Json<HeartBeatReq>) -> Result<Json<Value>, Errors> {
    let id = req.id;
    require_token(&headers, &state, addr, uri.path(), id, method.as_str().to_string(), Signature::Agent)
        .runtime_log_and_return(&state.logger)?;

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
            return Err(Errors::HeartbeatRejected {specification: format!("entry with id '{id}' has wrong strategy '{}", entry.strategy.to_simple_string())})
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

/// POST /agent/register:
/// 1. Extract client id from headers
/// 2. Check api key
/// 3. Validate request
/// 4. Normalize mac
/// 5. Register agent
/// 6. Get agent and derive agent key K
/// 7. Return id + agent_token (K as hex)
async fn register_agent(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>, method: Method, OriginalUri(uri): OriginalUri, headers: HeaderMap, Json(req): Json<AgentReq>) -> Result<Json<Value>, Errors> {
    let client_id = extract_client_id_from_headers(&headers, addr, uri.path().to_string()).runtime_log_and_return(&state.logger)?;

    require_token(&headers, &state, addr, uri.path(), client_id, method.as_str().to_string(), Signature::Client)
        .runtime_log_and_return(&state.logger)?;

    req.check_req().runtime_log_and_return(&state.logger)?;

    let hostname = req.hostname;

    let mac = AppState::normalize_mac(req.mac.as_str());

    let id = state.register_agent(hostname, mac).await.runtime_log_and_return(&state.logger)?;

    let agent = state.get_agent_with_id(id)
        .runtime_log_and_return(&state.logger)?;

    let k = agent.get_k(&state).runtime_log_and_return(&state.logger)?;

    Ok(Json(json!({"message": "agent registered successfully", "id": id, "agent_token": hex::encode(k)})))
}

/// DELETE /agent/delete/{id}:
/// 1. Extract client id from headers
/// 2. Check api key
/// 3. Delete agent (also stops its monitor)
/// 4. Log deletion
/// 5. Return message
async fn delete_agent(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>, method: Method, OriginalUri(uri): OriginalUri, headers: HeaderMap, Path(id): Path<Uuid>) -> Result<Json<Value>, Errors> {
    let client_id = extract_client_id_from_headers(&headers, addr, uri.path().to_string()).runtime_log_and_return(&state.logger)?;

    require_token(&headers, &state, addr, uri.path(), client_id, method.as_str().to_string(), Signature::Client)
        .runtime_log_and_return(&state.logger)?;

    state.delete_agent(id).await.runtime_log_and_return(&state.logger)?;

    Ok(Json(json!({"message": "successfully deleted agent"})))
}

/// Access-log middleware (runs around every request, also 404/405 and extractor errors):
/// 1. Copy method and path, start timer
/// 2. Run the rest of the chain (next.run -> handler)
/// 3. Choose log level from status: 5xx -> Error, 4xx -> Warn, else Info
/// 4. Write table line to access.log (method | path | status | ip | duration)
/// 5. Return response unchanged
pub async fn access_log(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>, req: Request, next: Next) -> Response {
    let method = req.method().clone();
    let path = req.uri().path().to_string();
    let start = Instant::now();

    let resp = next.run(req).await;

    let status = resp.status();
    let mode = if status.is_server_error() {
        LoggerMode::Error
    }
    else if status.is_client_error() {
        LoggerMode::Warn
    }
    else {
        LoggerMode::Info
    };

    state.logger.access_log(
        &format!(
            "{:<6} | {:<54} | {:>3} | {:<15} | {:>5} ms",
            method.as_str(),
            path,
            status.as_u16(),
            addr.ip().to_string(),
            start.elapsed().as_millis()
        ),
        mode
    );

    resp
}

/// POST /client/register:
/// 1. Check api key (missing -> NoApiKey, wrong -> InvalidApiKey)
/// 2. Validate request (name ≤ 50, platform ≤ 12, version ≤ 10, else -> InvalidDataGiven)
/// 3. Requester ip must be IPv4 (IPv6 -> Unknown)
/// 4. Register client (ip already registered -> ClientAlreadyExists)
/// 5. Get client and derive client key K
/// 6. Return id + client_token (K as hex)
pub async fn register_client(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>, _: Method, OriginalUri(uri): OriginalUri, headers: HeaderMap, Json(req): Json<ClientReq>) -> Result<Json<Value>, Errors> {
    require_api_key(&headers, &state, addr, uri.path()).runtime_log_and_return(&state.logger)?;

    req.check_req().runtime_log_and_return(&state.logger)?;
    
    let name = req.name.clone();
    let version = req.version.clone();
    let platform = req.platform.clone();
    let ip= match addr {
        SocketAddr::V4(ip) => ip.ip().clone(),
        SocketAddr::V6(_) => return Err(Errors::Unknown {e: "invalid Ip address".to_string()})
    };

    let id = state.register_client(name, version, platform, ip).await.runtime_log_and_return(&state.logger)?;

    let client = state.get_client_with_id(id).runtime_log_and_return(&state.logger)?;

    let k = client.get_k(&state).runtime_log_and_return(&state.logger)?;

    Ok(Json(json!({"message": "successfully registered client", "id": id, "client_token": hex::encode(k)})))
}

/// GET /client/info/{id}:
/// 1. Check auth: api key (admin) or client signature
/// 2. Signed client may only access itself (other id -> Forbidden, api key -> every id)
/// 3. Get client (none -> ClientNotFound)
/// 4. Return {"info": client}
pub async fn get_client_info(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>, method: Method, OriginalUri(uri): OriginalUri, headers: HeaderMap, Path(id): Path<Uuid>) -> Result<Json<Value>, Errors> {
    require_client_auth(&headers, &state, addr, &method, uri.path()).runtime_log_and_return(&state.logger)?;

    require_same_client(&headers, addr, uri.path(), id).runtime_log_and_return(&state.logger)?;

    let client = state.get_client_with_id(id).runtime_log_and_return(&state.logger)?;

    Ok(Json(json!({"info": client})))
}

/// POST /client/update:
/// 1. Check auth: api key (admin) or client signature
///    (body is parsed before auth -> broken body gives 400/422 before 401)
/// 2. Validate request (name ≤ 50, platform ≤ 12, version ≤ 10, else -> InvalidDataGiven)
/// 3. Signed client may only update itself (other id -> Forbidden, api key -> every id)
/// 4. Get old client (none -> ClientNotFound), keep its ip
/// 5. Build new client with name, version, platform from request
/// 6. Update client in DB + memory
/// 7. Return message + id
pub async fn update_client(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>, method: Method, OriginalUri(uri): OriginalUri, headers: HeaderMap, Json(req): Json<ClientUpdateReq>) -> Result<Json<Value>, Errors> {
    require_client_auth(&headers, &state, addr, &method, uri.path()).runtime_log_and_return(&state.logger)?;

    req.check_req().runtime_log_and_return(&state.logger)?;

    let id = req.id;

    require_same_client(&headers, addr, uri.path(), id).runtime_log_and_return(&state.logger)?;

    let client_old = state.get_client_with_id(id).runtime_log_and_return(&state.logger)?;

    let client_new = Client {
        id,
        name: req.name,
        ip: client_old.ip,
        version: req.version,
        platform: req.platform,
    };

    state.update_client(client_new).await.runtime_log_and_return(&state.logger)?;

    Ok(Json(json!({"message": "successfully updated client"})))
}

/// DELETE /client/delete/{id}:
/// 1. Check auth: api key (admin) or client signature
/// 2. Signed client may only delete itself (other id -> Forbidden, api key -> every id)
/// 3. Delete client from DB + memory (none -> ClientNotFound)
/// 4. Return message + id
pub async fn delete_client(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>, method: Method, OriginalUri(uri): OriginalUri, headers: HeaderMap, Path(id): Path<Uuid>) -> Result<Json<Value>, Errors> {
    require_client_auth(&headers, &state, addr, &method, uri.path()).runtime_log_and_return(&state.logger)?;

    require_same_client(&headers, addr, uri.path(), id).runtime_log_and_return(&state.logger)?;

    state.delete_client(id).await.runtime_log_and_return(&state.logger)?;

    Ok(Json(json!({"message": "successfully deleted client"})))
}

/// 1. Extract 'x-client-id' from headers (missing -> empty string)
/// 2. Parse to UUID (err -> InvalidSignature)
/// 3. Return ID
fn extract_client_id_from_headers(headers: &HeaderMap, addr: SocketAddr, path: String) -> Result<Uuid, Errors> {
    let client_id_str = headers.get("x-client-id").and_then(|id| id.to_str().ok()).unwrap_or_else(|| "");

    let id = Uuid::parse_str(client_id_str).map_err(|_| Errors::InvalidSignature {ip: addr.ip(), path})?;

    Ok(id)
}

pub async fn update_agent(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>, method: Method, OriginalUri(uri): OriginalUri, headers: HeaderMap, Json(req): Json<AgentUpdateReq>) -> Result<Json<Value>, Errors> {
    let client_id = extract_client_id_from_headers(&headers, addr, uri.path().to_string()).runtime_log_and_return(&state.logger)?;

    require_token(&headers, &state, addr, uri.path(), client_id, method.to_string(), Signature::Client).runtime_log_and_return(&state.logger)?;

    req.check_req().runtime_log_and_return(&state.logger)?;

    let agent_id = req.id;
    let hostname = req.hostname;

    state.update_agent(agent_id, hostname).await.runtime_log_and_return(&state.logger)?;

    Ok(Json(json!({"message": "successfully updated agent"})))
}

pub async fn get_agent_info(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>, method: Method, OriginalUri(uri): OriginalUri, headers: HeaderMap, Path(id): Path<Uuid>) -> Result<Json<Value>, Errors> {
    let client_id = extract_client_id_from_headers(&headers, addr, uri.path().to_string()).runtime_log_and_return(&state.logger)?;

    require_token(&headers, &state, addr, uri.path(), client_id, method.to_string(), Signature::Client).runtime_log_and_return(&state.logger)?;

    let agent = state.get_agent_with_id(id).runtime_log_and_return(&state.logger)?;

    Ok(Json(json!({"info": agent})))
}
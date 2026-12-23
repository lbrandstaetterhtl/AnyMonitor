pub mod router;
mod app_state;
pub mod requests;
pub mod errors;
pub mod monitor;
pub mod responses;
pub mod loops;
pub mod agent;
pub mod checks;
mod client;
pub mod db;
pub mod check_results;
pub mod auth;

use crate::app_state::AppState;
use crate::errors::{Errors, LogAndReturn};
use db::Db;
use helpers::logger::LoggerMode;
use helpers::{config::Config, logger::Logger};
use std::net::{IpAddr, SocketAddr};
use std::sync::{Arc, Mutex};
use std::time::Instant;
use axum::extract::{ConnectInfo, Request, State};
use axum::middleware::Next;
use axum::response::Response;
use sysinfo::System;
use tokio_util::sync::CancellationToken;

/// Server start:
/// 1. Load config (creates a default config if none exists; on error -> panic)
/// 2. Open DB file (on error -> panic)
/// 3. Build AppState: logger, load monitors and agents from DB (on error -> log + return)
/// 4. Check config: empty api_key -> warning, missing token_key -> abort
/// 5. Build router with access-log middleware
/// 6. Bind listener (port in use -> return error), log "Server started"
/// 7. Restart all non-paused monitors from DB
/// 8. Serve until Ctrl+C / SIGTERM (shutdown_signal cancels all loops)
/// 9. Wait up to 5 s per loop and log loops that failed, panicked or didn't stop
/// 10. Log "Server is shut down"
#[tokio::main]
async fn main() -> anyhow::Result<()> {
    let config = Config::load().expect("Couldn't load config, server didn't start");
    let db = Db::open(&config.db_file).await.expect("Couldn't open db file, server didn't start");

    let config_arc = Arc::new(config.clone());
    let logger_arc = Arc::new(Logger::new(config.runtime_log_file, config.monitor_log_dir, config.db_log_file, config.access_log_file));
    let monitors = db.load_monitors().await.runtime_log_and_return_anyhow(&logger_arc)?;
    let monitor_entries = Arc::new(Mutex::new(monitors));
    let running_loops = Arc::new(Mutex::new(Vec::new()));
    let shutdown = CancellationToken::new();
    let agents = db.load_agents().await.runtime_log_and_return_anyhow(&logger_arc)?;
    let agents_arc = Arc::new(Mutex::new(agents));
    let clients = db.load_clients().await.runtime_log_and_return_anyhow(&logger_arc)?;
    let clients_arc = Arc::new(Mutex::new(clients));
    let state = AppState {
        logger: logger_arc,
        config: config_arc,
        started_at: Instant::now(),
        system: Arc::new(Mutex::new(System::new()?)),
        monitor_entries,
        shutdown,
        running_loops,
        agents: agents_arc,
        clients: clients_arc,
        db
    };

    if config.api_key.is_empty() {
        state.logger.runtime_log("api key is empty in config", LoggerMode::Warn);
    }

    if config.token_key_clients.is_none() {
        state.logger.runtime_log("token_key_clients is missing in config, server didn't start", LoggerMode::Error);
        anyhow::bail!("token_key is missing in config");
    }
    
    if config.token_key_agents.is_none() {
        state.logger.runtime_log("token_key_agents is missing in config, server didn't start", LoggerMode::Error);
        anyhow::bail!("token_key_agent is missing in config");
    }

    let router = router::get_router()
        .layer(axum::middleware::from_fn_with_state(state.clone(), access_log))
        .with_state(state.clone());

    let socket_addr = SocketAddr::new(IpAddr::V4(config.address), config.port);
    let listener = tokio::net::TcpListener::bind(socket_addr).await?;
    println!("Listening on: {}", socket_addr);
    state.logger.runtime_log("Server started successfully!", LoggerMode::Info);

    state.restore_db_monitors().runtime_log_and_return_anyhow(&state.logger)?;

    axum::serve(listener, router.into_make_service_with_connect_info::<SocketAddr>())
        .with_graceful_shutdown(shutdown_signal(state.clone())).await?;

    for (id, handle) in state.get_all_handles().runtime_log_and_return_anyhow(&state.logger)? {
        match tokio::time::timeout(std::time::Duration::from_secs(5), handle).await {
            Ok(Ok(Ok(()))) => {}
            Ok(Ok(Err(code))) => {
                let mode = if matches!(code, Errors::Unknown { .. }) { LoggerMode::Error } else { LoggerMode::Warn };
                state.logger.runtime_log(&format!("loop {id} ended with error {code}"), mode)
            },
            Ok(Err(e)) if e.is_panic() => state.logger.runtime_log(&format!("loop {id} panicked"), LoggerMode::Error),
            Ok(Err(_)) => {}
            Err(_) => state.logger.runtime_log(&format!("loop {id} did not stop within 5s"), LoggerMode::Warn),
        }
    }

    state.logger.runtime_log("Server is shut down!", LoggerMode::Info);

    Ok(())
}

/// Wait for shutdown signal:
/// 1. Register Ctrl+C handler (on error -> panic)
/// 2. Register Ctrl+Close (Windows) / SIGTERM (Unix) handler (on error -> panic)
/// 3. Wait until one of both signals arrives
/// 4. Count running loops and log the shutdown
/// 5. Cancel shutdown token -> all loop tokens (child tokens) are cancelled
/// 6. Return -> axum stops accepting requests and finishes open ones
async fn shutdown_signal(state: AppState) {

    let ctrl_c = async {
        tokio::signal::ctrl_c()
            .await
            .expect("Strg+C-Handler couldn't register");
    };

    #[cfg(windows)]
    let terminate = async {
        tokio::signal::windows::ctrl_close()
            .expect("Close-Handler couldn't register")
            .recv()
            .await;
    };

    #[cfg(unix)]
    let terminate = async {
        tokio::signal::unix::signal(tokio::signal::unix::SignalKind::terminate())
            .expect("SIGTERM-Handler couldn't register")
            .recv()
            .await;
    };

    tokio::select! {
        _ = ctrl_c => {},
        _ = terminate => {},
    }

    let loop_count = state.running_loops.lock()
        .map(|v| v.len()).unwrap_or(0);

    state.logger.runtime_log(&format!("shutdown signal received, stopping running loops | count: {}", loop_count), LoggerMode::Info);

    state.shutdown.cancel();
}

/// Access-log middleware (runs around every request, also 404/405 and extractor errors):
/// 1. Copy method and path, start timer
/// 2. Run the rest of the chain (next.run -> handler)
/// 3. Choose log level from status: 5xx -> Error, 4xx -> Warn, else Info
/// 4. Write table line to access.log (method | path | status | ip | duration)
/// 5. Return response unchanged
async fn access_log(State(state): State<AppState>, ConnectInfo(addr): ConnectInfo<SocketAddr>, req: Request, next: Next) -> Response {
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
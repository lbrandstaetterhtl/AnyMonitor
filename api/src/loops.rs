use std::future::Future;
use std::net::Ipv4Addr;
use tokio::task::JoinHandle;
use tokio_util::sync::CancellationToken;
use uuid::Uuid;
use crate::app_state::AppState;
use crate::errors::{Errors, LogAndReturn};
use crate::{checks};
use crate::checks::RecordResult;

pub trait StratToLoop {
    fn run_loop(self, id: Uuid, state: AppState) -> impl Future<Output = Result<(), Errors>> + Send;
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
                    let result = checks::full_icmp_check(ip, timeout, state.clone(), entry.clone()).await;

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
                    let result = checks::full_tcp_check(ip, port, state.clone(), entry.clone(), timeout).await;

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
                    let result = checks::full_http_check(&client, ip, port, path.as_str(), https, state.clone(), entry.clone(), timeout).await;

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
                    let result = checks::check_heartbeat(*id, state.clone(), timeout, entry.interval_sec, entry.clone()).await;

                    result.record_result(state.clone(), *id).runtime_log_and_return(&state.logger)?
                }
            }
        }
    }
}
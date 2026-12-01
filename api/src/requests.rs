use crate::monitor::MonitorStrat;
use serde::{Deserialize, Serialize};
use std::net::Ipv4Addr;
use uuid::Uuid;

#[derive(Serialize, Deserialize)]
pub struct MonitorReq {
    pub target: Ipv4Addr,
    pub strategy: MonitorStrat,
    pub interval_sec: u64,
    pub timeout_ms: u64,
    pub logging: bool,
}

#[derive(Serialize, Deserialize)]
pub struct AgentReq {
    pub token: String,
    pub monitor_req: MonitorReq,
    pub hostname: String,
}

#[derive(Serialize, Deserialize)]
pub struct HeartBeatReq {
    pub uptime: u64,
    pub agent_version: String,
    pub id: Uuid
}
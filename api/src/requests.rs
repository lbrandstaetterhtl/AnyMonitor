use std::collections::HashMap;
use std::net::IpAddr;
use chrono::{DateTime, Local};
use crate::monitor::MonitorStrat;
use serde::{Deserialize, Serialize};
use uuid::Uuid;
use crate::app_state::AppState;
use crate::errors::Errors;

#[derive(Serialize, Deserialize)]
pub struct MonitorReq {
    pub strategy: MonitorStrat,
    pub interval_sec: u64,
    pub timeout_ms: u64,
    pub logging: bool
}

/// Validate request data (invalid -> InvalidDataGiven)
pub trait CheckReq {
    fn check_req(&self) -> Result<(), Errors>;
}

impl CheckReq for MonitorReq {
    /// Validate start monitor request:
    /// 1. timeout_ms must be 100..=15000
    /// 2. interval_sec must be 5..=3600
    /// 3. Heartbeat: mac must have 12 hex digits after normalizing
    fn check_req(&self) -> Result<(), Errors> {
        if self.timeout_ms < 100 || self.timeout_ms > 15000 {
            return Err(Errors::InvalidDataGiven);
        }

        if self.interval_sec < 5 || self.interval_sec > 3600 {
            return Err(Errors::InvalidDataGiven)
        }

        if let MonitorStrat::Heartbeat {mac} = &self.strategy {
            if AppState::normalize_mac(mac).len() != 12{
                return Err(Errors::InvalidDataGiven)
            }
        }

        Ok(())
    }
}

#[derive(Serialize, Deserialize)]
pub struct AgentReq {
    pub hostname: String,
    pub mac: String,
    pub ip_address: IpAddr,
}

impl CheckReq for AgentReq {
    /// Validate register agent request:
    /// 1. hostname max. 50 bytes
    /// 2. mac must have 12 hex digits after normalizing
    ///    (ip_address is not checked)
    fn check_req(&self) -> Result<(), Errors> {
        if self.hostname.len() > 50 {
            return Err(Errors::InvalidDataGiven)
        }

        if AppState::normalize_mac(&self.mac).len() != 12{
            return Err(Errors::InvalidDataGiven)
        }

        Ok(())
    }
}

#[derive(Serialize, Deserialize)]
pub struct HeartBeatReq {
    pub uptime: u64,
    pub agent_version: String,
    pub last_update: DateTime<Local>,
    pub pending_reboot: bool,
    pub logged_in_user: String,
    pub cpu_usage: f32,
    pub ram_usage: f32,
    pub pending_update: bool,
    pub volume_storage: HashMap<String, f32>,
    pub id: Uuid,
    pub mac: String
}

impl CheckReq for HeartBeatReq {
    /// Validate heartbeat request:
    /// 1. mac must have 12 hex digits after normalizing
    /// 2. agent_version max. 10 bytes
    /// 3. logged_in_user max. 100 bytes
    fn check_req(&self) -> Result<(), Errors> {
        if AppState::normalize_mac(&self.mac).len() != 12{
            return Err(Errors::InvalidDataGiven)
        }

        if self.agent_version.len() > 10 {
            return Err(Errors::InvalidDataGiven)
        }

        if self.logged_in_user.len() > 100 {
            return Err(Errors::InvalidDataGiven)
        }

        Ok(())
    }
}

pub enum Request {
    Agent(AgentReq),
    Heartbeat(HeartBeatReq),
    Monitor(MonitorReq)
}

#[derive(Serialize, Deserialize)]
pub struct ClientReq {
    pub name: String,
    pub version: String,
    pub platform: String
}

impl CheckReq for ClientReq {

    /// Validate register client request:
    /// 1. name max. 50 bytes
    /// 2. platform max. 12 bytes
    /// 3. version max. 10 bytes
    fn check_req(&self) -> Result<(), Errors> {
        if self.name.len() > 50 {
            return Err(Errors::InvalidDataGiven)
        }

        if self.platform.len() > 12 {
            return Err(Errors::InvalidDataGiven)
        }

        if self.version.len() > 10 {
            return Err(Errors::InvalidDataGiven)
        }

        Ok(())
    }
}

#[derive(Serialize, Deserialize)]
pub struct ClientUpdateReq {
    pub id: Uuid,
    pub name: String,
    pub version: String,
    pub platform: String
}

impl CheckReq for ClientUpdateReq {

    /// Validate update client request:
    /// 1. name max. 50 bytes
    /// 2. platform max. 12 bytes
    /// 3. version max. 10 bytes
    fn check_req(&self) -> Result<(), Errors> {
        if self.name.len() > 50 {
            return Err(Errors::InvalidDataGiven)
        }

        if self.platform.len() > 12 {
            return Err(Errors::InvalidDataGiven)
        }

        if self.version.len() > 10 {
            return Err(Errors::InvalidDataGiven)
        }

        Ok(())
    }
}
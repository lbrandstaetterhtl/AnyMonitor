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
            return Err(Errors::InvalidDataGiven {field: "timeout_ms".to_string(), reason: "must be between 100 and 15000 ms".to_string()});
        }

        if self.interval_sec < 5 || self.interval_sec > 3600 {
            return Err(Errors::InvalidDataGiven {field: "interval_sec".to_string(), reason: "must be between 5 and 3600 seconds".to_string()});
        }

        if let MonitorStrat::Heartbeat {mac} = &self.strategy {
            if AppState::normalize_mac(mac).len() != 12{
                return Err(Errors::InvalidDataGiven {field: "strategy.heartbeat.mac".to_string(), reason: "must be exactly 12 bytes after normalization".to_string()});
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
        if !(3..=50).contains(&self.hostname.len()) {
            return Err(Errors::InvalidDataGiven {field: "hostname".to_string(), reason: "must be less than 50 bytes".to_string()})
        }

        if AppState::normalize_mac(&self.mac).len() != 12{
            return Err(Errors::InvalidDataGiven {field: "mac".to_string(), reason: "must be exactly 12 bytes".to_string()})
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
            return Err(Errors::InvalidDataGiven {field: "mac".to_string(), reason: "must be exactly 12 bytes".to_string()})
        }

        if self.agent_version.len() > 10 {
            return Err(Errors::InvalidDataGiven {field: "agent_version".to_string(), reason: "must be less than 10 bytes".to_string() })
        }

        if self.logged_in_user.len() > 100 {
            return Err(Errors::InvalidDataGiven {field: "logged_in_user".to_string(), reason: "must be less than 100 bytes".to_string() })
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
    /// 1. name 3..=50 bytes
    /// 2. platform 3..=12 bytes
    /// 3. version 3..=10 byte
    fn check_req(&self) -> Result<(), Errors> {
        if !(3..=50).contains(&self.name.len()) {
            return Err(Errors::InvalidDataGiven {field: "name".to_string(), reason: "must be between 3 and 50 bytes".to_string()})
        }

        if !(3..=12).contains(&self.platform.len()) {
            return Err(Errors::InvalidDataGiven {field: "platform".to_string(), reason: "must be between 3 and 12 bytes".to_string()})
        }

        if !(3..=10).contains(&self.version.len()) {
            return Err(Errors::InvalidDataGiven {field: "version".to_string(), reason: "must be between 3 and 10 bytes".to_string()})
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
    /// 1. name 3..=50 bytes
    /// 2. platform 3..=12 bytes
    /// 3. version 3..=10 byte
    fn check_req(&self) -> Result<(), Errors> {
        if !(3..=50).contains(&self.name.len()) {
            return Err(Errors::InvalidDataGiven {field: "name".to_string(), reason: "must be between 3 and 50 bytes".to_string()})
        }

        if !(3..=12).contains(&self.platform.len()) {
            return Err(Errors::InvalidDataGiven {field: "platform".to_string(), reason: "must be between 3 and 12 bytes".to_string()})
        }

        if !(3..=10).contains(&self.version.len()) {
            return Err(Errors::InvalidDataGiven {field: "version".to_string(), reason: "must be between 3 and 10 bytes".to_string()})
        }

        Ok(())
    }
}

#[derive(Serialize, Deserialize)]
pub struct AgentUpdateReq {
    pub id: Uuid,
    pub hostname: String
}

impl CheckReq for AgentUpdateReq {
    fn check_req(&self) -> Result<(), Errors> {
        if !(3..=50).contains(&self.hostname.len()) {
            return Err(Errors::InvalidDataGiven {field: "hostname".to_string(), reason: "must be between 3 and 50 bytes".to_string()})
        }

        Ok(())
    }
}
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

pub trait CheckReq {
    fn check_req(&self) -> Result<(), Errors>;
}

impl CheckReq for MonitorReq {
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
    pub id: Uuid,
    pub mac: String
}

impl CheckReq for HeartBeatReq {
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
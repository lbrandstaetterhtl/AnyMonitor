use std::net::IpAddr;
use chrono::{DateTime, Local, Utc};
use hmac::{Hmac, KeyInit, Mac};
use serde::Serialize;
use sha2::Sha256;
use uuid::Uuid;
use crate::app_state::AppState;
use crate::checks::Heartbeat;
use crate::errors::Errors;

#[derive(Clone)]
pub struct Agent {
    pub hostname: String,
    pub mac: String,
    pub id: Uuid,
    pub beat: Option<Heartbeat>,
    pub last_beat: Option<DateTime<Local>>
}

#[derive(Serialize, Clone)]
#[serde(rename_all = "lowercase")]
pub struct AgentConfig {
    pub mac: String,
    pub hostname: String,
    pub agent_auth: AgentAuthConfig,
    pub agent_config: MonitorConfig
}

#[derive(Serialize, Clone)]
#[serde(rename_all = "lowercase")]
pub struct AgentAuthConfig {
    pub id: Uuid,
    pub agent_token: String
}

#[derive(Serialize, Clone)]
#[serde(rename_all = "lowercase")]
pub struct MonitorConfig {
    pub interval_sec: u64,
    pub timeout_ms: u64,
    pub logging: bool
}

impl Agent {
    /// Verify agent signature:
    /// 1. Parse timestamp as i64 (invalid -> UnauthorizedAgent)
    /// 2. Check timestamp is within ±60 s of server time (else -> UnauthorizedAgent)
    /// 3. Decode given hmac from hex (invalid -> UnauthorizedAgent)
    /// 4. Derive agent key K (get_k)
    /// 5. Calculate HMAC-SHA256 with K over mac + timestamp + path
    /// 6. Compare in constant time with given hmac (mismatch -> UnauthorizedAgent)
    pub fn verify_hmac(&self, hmac_hex: String, timestamp: String, state: &AppState, path: String, ip: IpAddr) -> Result<(), Errors> {
        let Ok(ts) = timestamp.parse::<i64>() else {
            return Err(Errors::UnauthorizedAgent { path, ip });
        };
        if Utc::now().timestamp().abs_diff(ts) > 60 {
            return Err(Errors::UnauthorizedAgent { path, ip });
        }

        let hmac = hex::decode(&hmac_hex).map_err(|_| Errors::UnauthorizedAgent {path: path.clone(), ip })?;

        let k_bytes = self.get_k(state)?;

        let mut mac: Hmac<Sha256> = Hmac::new_from_slice(k_bytes.as_slice())
            .map_err(|e| Errors::Unknown {e: e.to_string() })?;

        mac.update(&self.mac.as_bytes());
        mac.update(timestamp.as_bytes());
        mac.update(path.as_bytes());

        mac.verify_slice(&hmac).map_err(|_| Errors::UnauthorizedAgent {path: path.clone(), ip})?;

        Ok(())
    }

    /// Derive agent key K:
    /// 1. Read token_key from config (missing -> Unknown)
    /// 2. Create HMAC-SHA256 with token_key as key
    /// 3. Feed the 16 raw bytes of the agent id
    /// 4. Return the 32-byte result as K
    pub fn get_k(&self, state: &AppState) -> Result<Vec<u8>, Errors> {
        let token_key = match state.config.token_key {
            Some(k) => k,
            None => return Err(Errors::Unknown {e: "no token key in config".to_string()}),
        };

        let mut k: Hmac<Sha256> = Hmac::new_from_slice(token_key.as_slice())
            .map_err(|e| Errors::Unknown {e: e.to_string() })?;

        k.update(self.id.as_bytes());

        Ok(k.finalize().into_bytes().to_vec())
    }
}
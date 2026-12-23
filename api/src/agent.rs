use std::net::IpAddr;
use chrono::{DateTime, Local, Utc};
use hmac::{Hmac, KeyInit, Mac};
use serde::{Deserialize, Serialize};
use sha2::Sha256;
use uuid::Uuid;
use crate::app_state::AppState;
use crate::auth::Auth;
use crate::check_results::Heartbeat;
use crate::errors::Errors;

#[derive(Clone, Serialize, Deserialize)]
pub struct Agent {
    pub hostname: String,
    pub mac: String,
    pub id: Uuid,
    pub beat: Option<Heartbeat>,
    pub last_beat: Option<DateTime<Local>>
}

impl Auth for Agent {
    /// Verify agent signature:
    /// 1. Parse timestamp as i64 (invalid -> UnauthorizedAgent)
    /// 2. Check timestamp is within ±60 s of server time (else -> UnauthorizedAgent)
    /// 3. Decode given hmac from hex (invalid -> UnauthorizedAgent)
    /// 4. Derive agent key K (get_k)
    /// 5. Calculate HMAC-SHA256 with K over mac + timestamp + path + method
    /// 6. Compare in constant time with given hmac (mismatch -> UnauthorizedAgent)
    fn verify_hmac(&self, hmac_hex: String, timestamp: String, state: &AppState, path: String, ip: IpAddr, method: String) -> Result<(), Errors> {
        let Ok(ts) = timestamp.parse::<i64>() else {
            return Err(Errors::InvalidSignature { path, ip });
        };
        if Utc::now().timestamp().abs_diff(ts) > 60 {
            return Err(Errors::InvalidSignature { path, ip });
        }

        let hmac = hex::decode(&hmac_hex).map_err(|_| Errors::InvalidSignature {path: path.clone(), ip })?;

        let k_bytes = self.get_k(state)?;

        let mut mac: Hmac<Sha256> = Hmac::new_from_slice(k_bytes.as_slice())
            .map_err(|e| Errors::Unknown {e: e.to_string() })?;

        mac.update(&self.mac.as_bytes());
        mac.update("\n".as_bytes());
        mac.update(timestamp.as_bytes());
        mac.update("\n".as_bytes());
        mac.update(path.as_bytes());
        mac.update("\n".as_bytes());
        mac.update(method.as_bytes());

        mac.verify_slice(&hmac).map_err(|_| Errors::InvalidSignature {path: path.clone(), ip})?;

        Ok(())
    }

    /// Derive agent key K:
    /// 1. Read token_key_agents from config (missing -> Unknown)
    /// 2. Create HMAC-SHA256 with token_key as key
    /// 3. Feed the 16 raw bytes of the agent id
    /// 4. Return the 32-byte result as K
    fn get_k(&self, state: &AppState) -> Result<Vec<u8>, Errors> {
        let token_key = match state.config.token_key_agents {
            Some(k) => k,
            None => return Err(Errors::Unknown {e: "no token key in config".to_string()}),
        };

        let mut k: Hmac<Sha256> = Hmac::new_from_slice(token_key.as_slice())
            .map_err(|e| Errors::Unknown {e: e.to_string() })?;

        k.update(self.id.as_bytes());

        Ok(k.finalize().into_bytes().to_vec())
    }
}
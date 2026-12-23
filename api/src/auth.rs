use std::net::{IpAddr, SocketAddr};
use axum::http::{HeaderMap, Method};
use uuid::Uuid;
use helpers::config::Config;
use crate::app_state::AppState;
use crate::errors::Errors;
use subtle::ConstantTimeEq;

pub fn require_api_key(headers: &HeaderMap, state: &AppState, addr: SocketAddr, path: &str) -> Result<(), Errors> {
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
pub fn require_client_auth(headers: &HeaderMap, state: &AppState, addr: SocketAddr, method: &Method, path: &str) -> Result<(), Errors> {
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
pub fn require_same_client(headers: &HeaderMap, addr: SocketAddr, path: &str, target: Uuid) -> Result<(), Errors> {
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

pub enum Signature {
    Agent,
    Client
}

/// Check signature:
/// 1. Read x-hmac and x-timestamp headers
/// 2. One of them missing -> UnauthorizedClient / UnauthorizedAgent
/// 3. Get client / agent by id (none -> ClientNotFound) / (none -> AgentNotFound)
/// 4. Verify hmac (client.verify_hmac) / (agent.verify_hmac)
pub fn require_token(headers: &HeaderMap, state: &AppState, addr: SocketAddr, path: &str, id: Uuid, method: String, signature: Signature) -> Result<(), Errors> {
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

pub trait Auth {
    fn verify_hmac(&self, hmac_hex: String, timestamp: String, state: &AppState, path: String, ip: IpAddr, method: String) -> Result<(), Errors>;

    fn get_k(&self, state: &AppState) -> Result<Vec<u8>, Errors>;
}
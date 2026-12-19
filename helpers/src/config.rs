use std::path::PathBuf;
use serde::{Deserialize, Serialize};
use std::{env, fs};
use std::net::Ipv4Addr;
use rand;
use sha2::{Digest, Sha256};

#[derive(Serialize, Deserialize, Clone)]
pub struct Config {
    pub runtime_log_file: PathBuf,
    pub monitor_log_dir: PathBuf,
    pub address: Ipv4Addr,
    pub port: u16,
    pub api_key: [u8; 32],
    pub db_file: PathBuf,
    pub db_log_file: PathBuf,
    pub token_key_agents: Option<[u8; 32]>,
    pub token_key_clients: Option<[u8; 32]>,
    pub access_log_file: PathBuf
}

impl Config {
    /// Get path of the system config file:
    /// 1. Windows: %PROGRAMDATA%\AnyMonitor\config.json (fallback C:\ProgramData)
    /// 2. Other: /etc/anymonitor/config.json
    fn system_config_path() -> PathBuf {
        if cfg!(windows) {
            let base = std::env::var("PROGRAMDATA").unwrap_or_else(|_| r"C:\ProgramData".into());
            PathBuf::from(base).join("AnyMonitor").join("config.json")
        } else {
            PathBuf::from("/etc/anymonitor/config.json")
        }
    }

    /// Save config:
    /// 1. Get config path
    /// 2. Serialize config as pretty JSON (error -> String error)
    /// 3. Write file (error -> String error)
    pub fn save(&self) -> Result<(), String> {
        let config_path = Self::system_config_path();

        let str_content = serde_json::to_string_pretty(self).map_err(|e| e.to_string())?;

        fs::write(config_path, str_content).map_err(|e| e.to_string())
    }

    /// Load config:
    /// 1. Get config path
    /// 2. Create config directory if it doesn't exist (error -> String error)
    /// 3. No config file: build default config, save it, return it (token_key is None -> server won't start)
    /// 4. Read file (error -> String error)
    /// 5. Parse JSON (missing or wrong field -> String error)
    pub fn load() -> Result<Self, String> {
        let path = Self::system_config_path();

        if let Some(dir) = path.parent() {
            if !dir.exists() {
                fs::create_dir_all(dir).map_err(|e| e.to_string())?;
            }
        }

        if !path.exists() {
            let config = Self::default();
            config.save()?;

            return Ok(config)
        }

        let content = fs::read_to_string(path).map_err(|e| e.to_string())?;

        serde_json::from_str(&content).map_err(|e| e.to_string())
    }

    /// Hash a token:
    /// 1. SHA-256 over the token string
    /// 2. Return the 32-byte hash
    pub fn hash_token(token: &str) -> [u8; 32] {
        Sha256::digest(token.as_bytes()).into()
    }

    /// Build default config:
    /// 1. runtime.log, monitors/, db.log, access.log next to the config file
    /// 2. anymonitor.db in the current working directory (no working dir -> panic)
    /// 3. Address 127.0.0.1, port 8000, empty api_key, no token_key
    fn default() -> Self {
        let config_path = Self::system_config_path();
        let runtime_log_file = config_path.parent().unwrap().join("runtime.log");
        let monitor_log_dir = config_path.parent().unwrap().join("monitors");
        let db_file = env::current_dir().unwrap().join("anymonitor.db");
        let db_log_file = config_path.parent().unwrap().join("db.log");
        let access_log_file = config_path.parent().unwrap().join("access.log");
        let token_key_agents: [u8; 32] = rand::random();
        let token_key_clients: [u8; 32] = rand::random();

        Config {
            runtime_log_file, 
            monitor_log_dir, 
            address: Ipv4Addr::new(127, 0, 0, 1), 
            port: 8000, 
            api_key: Self::hash_token("abc"),
            db_file, 
            db_log_file, 
            token_key_agents: Some(token_key_agents), 
            token_key_clients: Some(token_key_clients), 
            access_log_file
        }
    }
}
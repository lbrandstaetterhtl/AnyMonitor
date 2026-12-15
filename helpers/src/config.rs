use std::path::PathBuf;
use serde::{Deserialize, Serialize};
use std::{env, fs};
use std::net::Ipv4Addr;

#[derive(Serialize, Deserialize, Clone)]
pub struct Config {
    pub runtime_log_file: PathBuf,
    pub monitor_log_dir: PathBuf,
    pub address: Ipv4Addr,
    pub port: u16,
    pub api_key: String,
    pub db_file: PathBuf,
    pub db_log_file: PathBuf,
    pub token_key: Option<[u8; 32]>,
    pub access_log_file: PathBuf
}

impl Config {
    fn system_config_path() -> PathBuf {
        if cfg!(windows) {
            let base = std::env::var("PROGRAMDATA").unwrap_or_else(|_| r"C:\ProgramData".into());
            PathBuf::from(base).join("AnyMonitor").join("config.json")
        } else {
            PathBuf::from("/etc/anymonitor/config.json")
        }
    }
    
    pub fn save(&self) -> Result<(), String> {
        let config_path = Self::system_config_path();
        
        let str_content = serde_json::to_string_pretty(self).map_err(|e| e.to_string())?;
        
        fs::write(config_path, str_content).map_err(|e| e.to_string())
    }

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

    fn default() -> Self {
        let config_path = Self::system_config_path();
        let runtime_log_file = config_path.parent().unwrap().join("runtime.log");
        let monitor_log_dir = config_path.parent().unwrap().join("monitors");
        let db_file = env::current_dir().unwrap().join("anymonitor.db");
        let db_log_file = config_path.parent().unwrap().join("db.log");
        let access_log_file = config_path.parent().unwrap().join("access_log.log");

        Config {runtime_log_file, monitor_log_dir, address: Ipv4Addr::new(127, 0, 0, 1), port: 8000, api_key: String::from(""), db_file, db_log_file, token_key: None, access_log_file}
    }
}
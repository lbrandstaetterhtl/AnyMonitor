use std::collections::{HashMap, VecDeque};
use std::net::Ipv4Addr;
use std::path::PathBuf;
use std::time::Duration;
use sqlx::sqlite::{SqliteConnectOptions, SqlitePoolOptions};
use sqlx::sqlite::SqliteJournalMode::Wal;
use sqlx::{Row, SqlitePool};
use uuid::Uuid;
use crate::errors::Errors;
use crate::monitor::{Agent, MonitorEntry, MonitorStrat};

#[derive(Clone)]
pub struct Db {
    pub pool: SqlitePool
}

impl Db {
    pub async fn open(path: &PathBuf) -> Result<Self, sqlx::Error> {
        let options = SqliteConnectOptions::new()
            .filename(path)
            .create_if_missing(true)
            .journal_mode(Wal);

        let pool = SqlitePoolOptions::new().max_connections(4).connect_with(options).await?;

        sqlx::query(
            "CREATE TABLE IF NOT EXISTS agents (
                id TEXT PRIMARY KEY,
                hostname TEXT NOT NULL,
                mac TEXT NOT NULL UNIQUE,
                token_hash BLOB NOT NULL
            )",
        ).execute(&pool).await?;

        sqlx::query(
            "CREATE TABLE IF NOT EXISTS monitors (
                id           TEXT PRIMARY KEY,
                ip_requester TEXT NOT NULL,
                interval_sec INTEGER NOT NULL,
                timeout_ms   INTEGER NOT NULL,
                logging      INTEGER NOT NULL,
                paused       INTEGER NOT NULL,
                strategy     TEXT NOT NULL,
                log_file     TEXT NOT NULL
            )",
        ).execute(&pool).await?;

        Ok(Self{pool})
    }

    pub async fn load_monitors(&self) -> Result<HashMap<Uuid, MonitorEntry>, Errors> {
        let rows = sqlx::query("SELECT id, ip_requester, interval_sec, timeout_ms, logging, paused, strategy, log_file FROM monitors")
            .fetch_all(&self.pool).await.map_err(|e| Errors::DBLoadTableError {table: "monitors".to_string(), e: e.to_string()})?;

        let mut monitors: HashMap<Uuid, MonitorEntry> = HashMap::new();

        let mut row_index: u16 = 0;
        for row in rows {
            let id_str: String = row.get("id");
            let ip_requester_str: String = row.get("ip_requester");
            let strat_str: String = row.get("strategy");

            let id = Uuid::parse_str(&id_str).map_err(|e| Errors::DBLoadRowError {table: "monitors".to_string(), row: row_index, e: e.to_string()})?;
            let ip_requester = ip_requester_str.parse::<Ipv4Addr>().map_err(|e| Errors::DBLoadRowError {table: "monitors".to_string(), row: row_index, e: e.to_string()})?;
            let strategy = serde_json::from_str::<MonitorStrat>(&strat_str).map_err(|e| Errors::DBLoadRowError {table: "monitors".to_string(), row: row_index, e: e.to_string()})?;

            let interval_sec: i64 = row.get("interval_sec");
            let timeout_ms: i64 = row.get("timeout_ms");

            let monitor = MonitorEntry {
                ip_requester,
                interval_sec: interval_sec as u64,
                history: VecDeque::new(),
                strategy,
                paused: row.get("paused"),
                timeout: Duration::from_millis(timeout_ms as u64),
                logging: row.get("logging"),
                log_file: row.get("log_file")
            };

            monitors.insert(id, monitor);
            row_index += 1;
        }

        Ok(monitors)
    }

    pub async fn load_agents(&self) -> Result<Vec<Agent>, Errors> {
        let rows = sqlx::query("SELECT id, hostname, mac, token_hash FROM agents")
            .fetch_all(&self.pool).await.map_err(|e| Errors::DBLoadTableError {table: "agents".to_string(), e: e.to_string()})?;

        let mut agents: Vec<Agent> = Vec::new();

        let mut row_index: u16 = 0;
        for row in rows {
            let id_str: String = row.get("id");
            let token_vec: Vec<u8> = row.get("token_hash");

            let id = Uuid::parse_str(&id_str).map_err(|e| Errors::DBLoadRowError {table: "agents".to_string(), row: row_index, e: e.to_string()})?;
            let token = <[u8; 32]>::try_from(token_vec).map_err(|_| Errors::DBLoadRowError {table: "agents".to_string(), row: row_index, e: "N/A".to_string()})?;

            let agent = Agent {
                hostname: row.get("hostname"),
                mac: row.get("mac"),
                token,
                id,
                beat: None,
                last_beat: None
            };

            agents.push(agent);
            row_index += 1;
        }

        Ok(agents)
    }

    pub async fn insert_agent(&self, agent: Agent) -> Result<(), Errors> {
        let result = sqlx::query("INSERT INTO agents (id, hostname, mac, token_hash) VALUES (?,?,?,?)")
            .bind(agent.id.to_string())
            .bind(&agent.hostname)
            .bind(&agent.mac)
            .bind(agent.token.to_vec())
            .execute(&self.pool)
            .await;

        match result {
            Ok(_) => Ok(()),
            Err(e) if is_unique_violation(&e) => Err(Errors::AgentAlreadyExists {mac: agent.mac}),
            Err(e) => Err(Errors::DBInsertError {table: "agents".to_string(), e: e.to_string()})
        }
    }

    pub async fn insert_monitor(&self, entry: MonitorEntry, id: Uuid) -> Result<(), Errors> {
        let strat = serde_json::to_string(&entry.strategy).unwrap_or_default();
        let result = sqlx::query("INSERT INTO monitors (id, ip_requester, interval_sec, timeout_ms, logging, paused, strategy, log_file) VALUES (?,?,?,?,?,?,?,?)")
            .bind(id.to_string())
            .bind(entry.ip_requester.to_string())
            .bind(entry.interval_sec as i64)
            .bind(entry.timeout.as_millis() as i64)
            .bind(entry.logging)
            .bind(entry.paused)
            .bind(strat)
            .bind(&entry.log_file)
            .execute(&self.pool)
            .await;

        match result {
            Ok(_) => Ok(()),
            Err(e) if is_unique_violation(&e) => Err(Errors::EntryAlreadyExists {id}),
            Err(e) => Err(Errors::DBInsertError {table: "monitors".to_string(), e: e.to_string()})
        }
    }

    pub async fn delete_monitor(&self, id: Uuid) -> Result<(), Errors> {
        match sqlx::query("DELETE FROM monitors WHERE id = ?")
            .bind(id.to_string())
            .execute(&self.pool)
            .await {
            Ok(_) => Ok(()),
            Err(e) => Err(Errors::DBDeleteError {table: "monitors".to_string(), e: e.to_string()})
        }
    }

    pub async fn set_paused(&self, id: Uuid, paused: bool) -> Result<(), Errors> {
        match sqlx::query("UPDATE monitors SET paused = ? WHERE id = ?")
            .bind(paused)
            .bind(id.to_string())
            .execute(&self.pool)
            .await {
            Ok(_) => Ok(()),
            Err(e) => Err(Errors::DBUpdateError {table: "monitors".to_string(), value: "paused".to_string(), e: e.to_string()})
        }
    }

    pub async fn delete_agent(&self, id: Uuid) -> Result<(), Errors> {
        match sqlx::query("DELETE FROM agents WHERE id = ?")
            .bind(id.to_string())
            .execute(&self.pool)
            .await {
            Ok(_) => Ok(()),
            Err(e) => Err(Errors::DBDeleteError {table: "agents".to_string(), e: e.to_string()})
        }
    }
}

fn is_unique_violation(e: &sqlx::Error) -> bool {
    e.as_database_error().map(|d| d.is_unique_violation()).unwrap_or(false)
}
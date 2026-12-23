use std::collections::{HashMap, VecDeque};
use std::net::Ipv4Addr;
use std::path::PathBuf;
use std::str::FromStr;
use std::time::Duration;
use sqlx::sqlite::{SqliteConnectOptions, SqlitePoolOptions};
use sqlx::sqlite::SqliteJournalMode::Wal;
use sqlx::{Row, SqlitePool};
use uuid::Uuid;
use crate::agent::Agent;
use crate::check_results::CheckResult;
use crate::client::Client;
use crate::errors::Errors;
use crate::monitor::{MonitorEntry, MonitorStrat};

#[derive(Clone)]
pub struct Db {
    pub pool: SqlitePool
}

impl Db {
    /// Open database:
    /// 1. Options: file path, create if missing, WAL mode
    /// 2. Create pool (max. 4 connections)
    /// 3. Create table agents if it doesn't exist
    /// 4. Create table monitors if it doesn't exist
    /// 5. Create table clients if it doesn't exist
    /// 6. Return Db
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
                mac TEXT NOT NULL UNIQUE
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

        sqlx::query(
            "CREATE TABLE IF NOT EXISTS clients (
                id TEXT PRIMARY KEY,
                name TEXT NOT NULL,
                ip TEXT NOT NULL UNIQUE,
                platform TEXT NOT NULL,
                version TEXT NOT NULL
            )",
        ).execute(&pool).await?;

        sqlx::query(
            "CREATE TABLE IF NOT EXISTS monitor_histories (
                id TEXT PRIMARY KEY,
                data TEXT NOT NULL DEFAULT '[]'
            )",
        ).execute(&pool).await?;

        Ok(Self{pool})
    }

    /// Load all monitors:
    /// 1. Select all rows (error -> DBLoadTableError)
    /// 2. Per row: parse id, ip_requester, strategy JSON (error -> DBLoadRowError with row index)
    ///    (row.get panics on wrong column type)
    /// 3. Build MonitorEntry with empty history
    /// 4. Insert into map
    /// 5. Return map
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

            let interval_sec: u64 = row.get("interval_sec");
            let timeout_ms: i64 = row.get("timeout_ms");

            let history = self.load_history(id).await?;

            let monitor = MonitorEntry {
                ip_requester,
                interval_sec,
                history,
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

    pub async fn load_history(&self, id: Uuid) -> Result<VecDeque<CheckResult>, Errors> {
        let row = sqlx::query_as::<_, (Vec<u8>,)>(
            "SELECT data FROM monitor_histories WHERE id = ?"
        )
            .bind(id.to_string())
            .fetch_optional(&self.pool)
            .await
            .map_err(|e| Errors::DBLoadTableError {
                table: "monitor_histories".to_string(),
                e: e.to_string(),
            })?;

        let history = match row {
            Some((bytes,)) => serde_json::from_slice::<VecDeque<CheckResult>>(&bytes)
                .map_err(|e| Errors::DBLoadTableError {
                    table: "monitor_histories".to_string(),
                    e: e.to_string(),
                })?,
            None => VecDeque::new(),
        };

        Ok(history)
    }

    /// Load all agents:
    /// 1. Select all rows (error -> DBLoadTableError)
    /// 2. Per row: parse id (error -> DBLoadRowError with row index)
    /// 3. Build Agent without heartbeat
    /// 4. Push into list
    /// 5. Return list
    pub async fn load_agents(&self) -> Result<Vec<Agent>, Errors> {
        let rows = sqlx::query("SELECT id, hostname, mac FROM agents")
            .fetch_all(&self.pool).await.map_err(|e| Errors::DBLoadTableError {table: "agents".to_string(), e: e.to_string()})?;

        let mut agents: Vec<Agent> = Vec::new();

        let mut row_index: u16 = 0;
        for row in rows {
            let id_str: String = row.get("id");

            let id = Uuid::parse_str(&id_str).map_err(|e| Errors::DBLoadRowError {table: "agents".to_string(), row: row_index, e: e.to_string()})?;

            let agent = Agent {
                hostname: row.get("hostname"),
                mac: row.get("mac"),
                id,
                beat: None,
                last_beat: None
            };

            agents.push(agent);
            row_index += 1;
        }

        Ok(agents)
    }

    /// Load all clients:
    /// 1. Select all rows (error -> DBLoadTableError)
    /// 2. Per row: parse id and ip as Ipv4Addr (error -> DBLoadRowError with row index)
    ///    (row.get panics on wrong column type)
    /// 3. Build Client
    /// 4. Push into list
    /// 5. Return list
    pub async fn load_clients(&self) -> Result<Vec<Client>, Errors> {
        let rows = sqlx::query("SELECT id, name, ip, platform, version FROM clients")
            .fetch_all(&self.pool).await.map_err(|e| Errors::DBLoadTableError {table: "clients".to_string(), e: e.to_string()})?;

        let mut clients: Vec<Client> = Vec::new();

        let mut row_index: u16 = 0;
        for row in rows {
            let id_str: String = row.get("id");

            let id = Uuid::parse_str(&id_str).map_err(|e| Errors::DBLoadRowError {table: "clients".to_string(), row: row_index, e: e.to_string()})?;

            let ip_str: String = row.get("ip");

            let ip = Ipv4Addr::from_str(ip_str.as_str()).map_err(|e| Errors::DBLoadRowError {table: "clients".to_string(), row: row_index, e: e.to_string()})?;

            let client = Client {
                id,
                name: row.get("name"),
                ip,
                version: row.get("version"),
                platform: row.get("platform")
            };

            clients.push(client);
            row_index += 1;
        }

        Ok(clients)
    }

    /// Insert agent:
    /// 1. INSERT id, hostname, mac
    /// 2. Unique violation (mac exists) -> AgentAlreadyExists, other error -> DBInsertError
    pub async fn insert_agent(&self, agent: &Agent) -> Result<(), Errors> {
        let result = sqlx::query("INSERT INTO agents (id, hostname, mac) VALUES (?,?,?)")
            .bind(agent.id.to_string())
            .bind(&agent.hostname)
            .bind(&agent.mac)
            .execute(&self.pool)
            .await;

        match result {
            Ok(_) => Ok(()),
            Err(e) if is_unique_violation(&e) => Err(Errors::AgentAlreadyExists {mac: agent.mac.clone()}),
            Err(e) => Err(Errors::DBInsertError {table: "agents".to_string(), e: e.to_string()})
        }
    }

    /// Insert monitor:
    /// 1. Serialize strategy as JSON (error -> empty string)
    /// 2. INSERT all fields
    /// 3. Unique violation (id exists) -> EntryAlreadyExists, other error -> DBInsertError
    pub async fn insert_monitor(&self, entry: &MonitorEntry, id: Uuid) -> Result<(), Errors> {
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
            Ok(_) => {},
            Err(e) if is_unique_violation(&e) => return Err(Errors::EntryAlreadyExists {id}),
            Err(e) => return Err(Errors::DBInsertError {table: "monitors".to_string(), e: e.to_string()})
        };

        let result = sqlx::query("INSERT INTO monitor_histories (id) VALUES (?)")
        .bind(id.to_string())
        .execute(&self.pool)
        .await;

        match result {
            Ok(_) => Ok(()),
            Err(e) => Err(Errors::DBInsertError {table: "monitor_histories".to_string(), e: e.to_string()})
        }
    }

    /// Insert client:
    /// 1. INSERT id, name, ip, platform, version
    /// 2. Unique violation (id or ip exists) -> ClientAlreadyExists, other error -> DBInsertError
    pub async fn insert_client(&self, client: &Client) -> Result<(), Errors> {
        let result = sqlx::query("Insert into clients (id, name, ip, platform, version) VALUES (?, ?, ?, ?, ?)")
        .bind(client.id.to_string())
        .bind(client.name.to_string())
        .bind(client.ip.to_string())
        .bind(client.platform.to_string())
        .bind(client.version.to_string())
        .execute(&self.pool)
        .await;

        match result {
            Ok(_) => Ok(()),
            Err(e) if is_unique_violation(&e) => Err(Errors::ClientAlreadyExists {id: client.id}),
            Err(e) => Err(Errors::DBInsertError {table: "clients".to_string(), e: e.to_string()})
        }
    }

    /// Delete monitor:
    /// 1. DELETE by id (no row -> still Ok)
    /// 2. Error -> DBDeleteError
    pub async fn delete_monitor(&self, id: Uuid) -> Result<(), Errors> {
        match sqlx::query("DELETE FROM monitors WHERE id = ?")
            .bind(id.to_string())
            .execute(&self.pool)
            .await {
            Ok(_) => Ok(()),
            Err(e) => Err(Errors::DBDeleteError {table: "monitors".to_string(), e: e.to_string()})
        }
    }

    /// Update paused flag:
    /// 1. UPDATE paused by id (no row -> still Ok)
    /// 2. Error -> DBUpdateError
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

    /// Delete agent:
    /// 1. DELETE by id (no row -> still Ok)
    /// 2. Error -> DBDeleteError
    pub async fn delete_agent(&self, id: Uuid) -> Result<(), Errors> {
        match sqlx::query("DELETE FROM agents WHERE id = ?")
            .bind(id.to_string())
            .execute(&self.pool)
            .await {
            Ok(_) => Ok(()),
            Err(e) => Err(Errors::DBDeleteError {table: "agents".to_string(), e: e.to_string()})
        }
    }

    /// Delete client:
    /// 1. DELETE by id (no row -> still Ok)
    /// 2. Error -> DBDeleteError
    pub async fn delete_client(&self, id: Uuid) -> Result<(), Errors> {
        match sqlx::query("DELETE FROM clients WHERE id = ?")
            .bind(id.to_string())
            .execute(&self.pool)
            .await {
            Ok(_) => Ok(()),
            Err(e) => Err(Errors::DBDeleteError {table: "clients".to_string(), e: e.to_string()})
        }
    }

    /// Update client:
    /// 1. UPDATE name, platform, version by id (ip and id stay unchanged)
    /// 2. No row affected -> ClientNotFound
    /// 3. Error -> DBUpdateError
    pub async fn update_client(&self, client: &Client) -> Result<(), Errors> {
        let result = sqlx::query("UPDATE clients SET name = ?, platform = ?, version = ? WHERE id = ?")
            .bind(client.name.to_string())
            .bind(client.platform.to_string())
            .bind(client.version.to_string())
            .bind(client.id.to_string())
            .execute(&self.pool)
            .await;

        match result {
            Ok(r) if r.rows_affected() == 0 => Err(Errors::ClientNotFound {id: client.id}),
            Ok(_) => Ok(()),
            Err(e) => Err(Errors::DBUpdateError {table: "clients".to_string(), value: "name, platform, version".to_string(), e: e.to_string()})
        }
    }

    pub async fn update_agent_hostname(&self, agent: &Agent) -> Result<(), Errors> {
        let result = sqlx::query("UPDATE agents SET hostname = ? WHERE id = ?")
        .bind(agent.hostname.to_string())
        .bind(agent.id.to_string())
        .execute(&self.pool)
        .await;

        match result {
            Ok(r) if r.rows_affected() == 0 => Err(Errors::AgentNotFound {id: agent.id}),
            Ok(_) => Ok(()),
            Err(e) => Err(Errors::DBUpdateError {table: "agents".to_string(), value: "hostname".to_string(), e: e.to_string()})
        }
    }

    pub async fn append_result_to_history(&self, result: &CheckResult, id: Uuid) -> Result<(), Errors> {
        let data = serde_json::to_string(&result).map_err(|e| Errors::Unknown {e: e.to_string()})?;
        let result = sqlx::query("UPDATE monitor_histories SET data = json_insert(data, '$[#]', json(?)) WHERE id = ?")
        .bind(data)
        .bind(id.to_string())
        .execute(&self.pool)
        .await;

        match result {
            Ok(r) if r.rows_affected() == 0 => return Err(Errors::EntryNotFound {id}),
            Ok(_) => {},
            Err(e) => return Err(Errors::DBUpdateError {table: "monitor_histories".to_string(), value: "data".to_string(), e: e.to_string()})
        }

        sqlx::query("UPDATE monitor_histories SET data = json_remove(data, '$[0]') WHERE id = ? AND json_array_length(data) > ?")
            .bind(id.to_string())
            .bind(100)
            .execute(&self.pool)
            .await
            .map_err(|e| Errors::DBUpdateError {table: "monitor_histories".to_string(), value: "data".to_string(), e: e.to_string()})?;

        Ok(())
    }

    /// Delete history of a monitor:
    /// 1. DELETE by id (no row -> still Ok)
    /// 2. Error -> DBDeleteError
    pub async fn delete_history(&self, id: Uuid) -> Result<(), Errors> {
        sqlx::query("DELETE FROM monitor_histories WHERE id = ?")
            .bind(id.to_string())
            .execute(&self.pool)
            .await
            .map(|_| ())
            .map_err(|e| Errors::DBDeleteError {table: "monitor_histories".to_string(), e: e.to_string()})
    }
}

/// Check for UNIQUE constraint error:
/// 1. Database error with unique violation -> true
/// 2. Everything else -> false
fn is_unique_violation(e: &sqlx::Error) -> bool {
    e.as_database_error().map(|d| d.is_unique_violation()).unwrap_or(false)
}
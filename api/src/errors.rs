use std::net::IpAddr;
use axum::Json;
use axum::response::{IntoResponse, Response};
use reqwest::StatusCode;
use serde_json::json;
use uuid::Uuid;
use thiserror::Error;

#[derive(Debug, Error)]
pub enum Errors {
    #[error("entry with id '{id}' not found")]
    EntryNotFound { id: Uuid },

    #[error("loop with id '{id}' not found")]
    LoopNotFound { id: Uuid },

    #[error("Blocked unauthorized request to '{path}' from '{ip}' | signature couldn't be verified")]
    InvalidSignature { ip: IpAddr, path: String},

    #[error("request data was not processable (field: '{field}') | {reason}")]
    InvalidDataGiven {field: String, reason: String},

    #[error("monitor with id '{id}' is already paused")]
    AlreadyPaused { id: Uuid },

    #[error("monitor with id '{id}' is not paused")]
    NotPaused { id: Uuid },

    #[error("agent with id '{id}' not found")]
    AgentNotFound { id: Uuid },

    #[error("agent with mac '{mac}' not found")]
    AgentMacNotFound { mac: String },

    #[error("client with id '{id}' not found")]
    ClientNotFound { id: Uuid },

    #[error("client with mac '{name}' not found")]
    ClientNameNotFound { name: String },

    #[error("couldn't load table '{table}' from db (Error: {e})")]
    DBLoadTableError {table: String, e: String},

    #[error("couldn't load row '{row}' in table '{table}' from db (Error: {e})")]
    DBLoadRowError {table: String, row: u16, e: String},

    #[error("couldn't insert in table '{table}' (Error: {e})")]
    DBInsertError {table: String, e: String},

    #[error("agent with mac '{mac}' already exists")]
    AgentAlreadyExists {mac: String},

    #[error("couldn't delete from table '{table}' (Error: {e})")]
    DBDeleteError {table: String, e: String},

    #[error("couldn't update value '{value}' in table '{table}' (Error: {e})")]
    DBUpdateError {table: String, value: String, e: String},

    #[error("monitor with id '{id}' already exists")]
    EntryAlreadyExists {id: Uuid},

    #[error("unknown error occurred (Error: {e})")]
    Unknown {e: String},

    #[error("heartbeat rejected because {specification}")]
    HeartbeatRejected { specification: String },

    #[error("log file not found for id '{id}'")]
    LogFileNotFound { id: Uuid },

    #[error("monitor is not started, pleas start it first (id: '{id}')!")]
    MonitorNotStarted { id: Uuid },

    #[error("client with id '{id}' already exists")]
    ClientAlreadyExists { id: Uuid },
    
    #[error("Blocked unauthorized request to '{path}' from '{ip}' | invalid api key")]
    InvalidApiKey {path: String, ip: IpAddr},
    
    #[error("Blocked unauthorized request to '{path}' from '{ip}' | no api key")]
    NoApiKey {path: String, ip: IpAddr},

    #[error("Blocked request to '{path}' from '{ip}' | client '{given}' is not allowed to access client '{target}'")]
    Forbidden { ip: IpAddr, path: String, given: Uuid, target: Uuid },

    #[error("invalid ip format")]
    InvalidIpFormat,
}

impl Errors {
    /// Map error to HTTP status:
    /// not found -> 404, auth -> 401, invalid data -> 400, conflicts -> 409,
    /// heartbeat rejected -> 406, DB errors / unknown -> 500
    pub fn to_status_code(&self) -> StatusCode {
        match self {
            Errors::EntryNotFound {..} => StatusCode::NOT_FOUND,
            Errors::LoopNotFound {..} => StatusCode::NOT_FOUND,
            Errors::InvalidDataGiven {..} => StatusCode::BAD_REQUEST,
            Errors::AlreadyPaused {..} => StatusCode::CONFLICT,
            Errors::NotPaused {..} => StatusCode::CONFLICT,
            Errors::AgentNotFound {..} => StatusCode::NOT_FOUND,
            Errors::AgentMacNotFound {..} => StatusCode::NOT_FOUND,
            Errors::DBLoadTableError {..} => StatusCode::INTERNAL_SERVER_ERROR,
            Errors::DBLoadRowError {..} => StatusCode::INTERNAL_SERVER_ERROR,
            Errors::DBInsertError {..} => StatusCode::INTERNAL_SERVER_ERROR,
            Errors::AgentAlreadyExists {..} => StatusCode::CONFLICT,
            Errors::DBDeleteError {..} => StatusCode::INTERNAL_SERVER_ERROR,
            Errors::DBUpdateError {..} => StatusCode::INTERNAL_SERVER_ERROR,
            Errors::EntryAlreadyExists {..} => StatusCode::CONFLICT,
            Errors::Unknown {..} => StatusCode::INTERNAL_SERVER_ERROR,
            Errors::HeartbeatRejected {..} => StatusCode::NOT_ACCEPTABLE,
            Errors::LogFileNotFound {..} => StatusCode::NOT_FOUND,
            Errors::MonitorNotStarted {..} => StatusCode::NOT_FOUND,
            Errors::ClientNameNotFound {..} => StatusCode::NOT_FOUND,
            Errors::ClientNotFound {..} => StatusCode::NOT_FOUND,
            Errors::ClientAlreadyExists {..} => StatusCode::CONFLICT,
            Errors::InvalidSignature {..} => StatusCode::UNAUTHORIZED,
            Errors::NoApiKey {..} => StatusCode::UNAUTHORIZED,
            Errors::InvalidApiKey {..} => StatusCode::UNAUTHORIZED,
            Errors::Forbidden {..} => StatusCode::FORBIDDEN,
            Errors::InvalidIpFormat {..} => StatusCode::BAD_REQUEST,
        }
    }

    /// Build message for the client:
    /// 1. DB errors + Unknown -> "internal server error" (hides internal details)
    /// 2. Everything else -> error text
    pub fn client_message(&self) -> String {
        match self {
            Errors::DBLoadTableError { .. }
            | Errors::DBLoadRowError { .. }
            | Errors::DBInsertError { .. }
            | Errors::DBDeleteError { .. }
            | Errors::DBUpdateError { .. }
            | Errors::Unknown { .. } => "internal server error".to_string(),
            _ => self.to_string(),
        }
    }
}

impl IntoResponse for Errors {
    /// Convert error to HTTP response:
    /// 1. Get status code
    /// 2. Build body {"error": client_message}
    /// 3. Return response
    fn into_response(self) -> Response {
        let status = self.to_status_code();
        let body = Json(json!({
            "error": self.client_message()
        }));
        (status, body).into_response()
    }
}

use helpers::logger::{Logger, LoggerMode};

/// Log an error and pass it on
pub trait LogAndReturn<T> {

    fn db_log_and_return(self, logger: &Logger) -> Result<T, Errors>;

    fn runtime_log_and_return_anyhow(self, logger: &Logger) -> Result<T, anyhow::Error>;

    fn runtime_log_and_return(self, logger: &Logger) -> Result<T, Errors>;
}

impl<T> LogAndReturn<T> for Result<T, Errors> {

    /// Log to db.log and return:
    /// 1. Ok -> unchanged
    /// 2. AgentAlreadyExists / EntryAlreadyExists -> no log (normal conflicts)
    /// 3. Other errors: Unknown -> Error, rest -> Warn, write to db.log
    /// 4. Return error unchanged
    fn db_log_and_return(self, logger: &Logger) -> Result<T, Errors> {
        self.map_err(|e| {
            if !matches!(e, Errors::AgentAlreadyExists { .. } | Errors::EntryAlreadyExists { .. }) {
                let mode = if matches!(e, Errors::Unknown { .. }) { LoggerMode::Error } else { LoggerMode::Warn };
                logger.db_log(&e.to_string(), mode);
            }
            e
        })
    }

    /// Log to runtime.log and convert to anyhow (for main):
    /// 1. Ok -> unchanged
    /// 2. Error: Unknown -> Error, rest -> Warn, write to runtime.log
    /// 3. Return error as anyhow::Error
    fn runtime_log_and_return_anyhow(self, logger: &Logger) -> Result<T, anyhow::Error> {
        self.map_err(|e| {
            let mode = if matches!(e, Errors::Unknown { .. }) { LoggerMode::Error } else { LoggerMode::Warn };
            logger.runtime_log(&e.to_string(), mode);
            anyhow::Error::new(e)
        })
    }

    /// Log to runtime.log and return:
    /// 1. Ok -> unchanged
    /// 2. Error: Unknown -> Error, rest -> Warn, write to runtime.log
    /// 3. Return error unchanged
    fn runtime_log_and_return(self, logger: &Logger) -> Result<T, Errors> {
        self.map_err(|e| {
            let mode = if matches!(e, Errors::Unknown { .. }) { LoggerMode::Error } else { LoggerMode::Warn };
            logger.runtime_log(&e.to_string(), mode);
            e
        })
    }
}
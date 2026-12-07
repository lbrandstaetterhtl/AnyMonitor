use std::net::IpAddr;
use reqwest::StatusCode;
use uuid::Uuid;
use thiserror::Error;

#[derive(Debug, Error)]
pub enum Errors {
    #[error("entry with id '{id}' not found")]
    EntryNotFound { id: Uuid },

    #[error("loop with id '{id}' not found")]
    LoopNotFound { id: Uuid },

    #[error("Blocked unauthorized request to '{path}' from '{ip}' | no api key was given")]
    NoApiKey { ip: IpAddr , path: String},

    #[error("Blocked unauthorized request to '{path}' from '{ip}' | invalid api key was given")]
    InvalidApiKey { ip: IpAddr , path: String},

    #[error("request data was not processable")]
    InvalidDataGiven,

    #[error("monitor with id '{id}' is already paused")]
    AlreadyPaused { id: Uuid },

    #[error("monitor with id '{id}' is not paused")]
    NotPaused { id: Uuid },

    #[error("Blocked unauthorized request to '{path}' from '{ip}' | invalid agent token was given")]
    InvalidAgentToken {ip: IpAddr, path: String},

    #[error("Blocked unauthorized request to '{path}' from '{ip}' | no agent token was given")]
    NoAgentToken {ip: IpAddr, path: String},

    #[error("agent with id '{id}' not found")]
    AgentNotFound { id: Uuid },

    #[error("agent with mac '{mac}' not found")]
    AgentMacNotFound { mac: String },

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
    Unknown {e: String}
    
}

impl Errors {
    pub fn to_status_code(&self) -> StatusCode {
        match self {
            Errors::EntryNotFound {id: _} => StatusCode::NOT_FOUND,
            Errors::LoopNotFound {id: _} => StatusCode::NOT_FOUND,
            Errors::NoApiKey {ip: _, path: _} => StatusCode::UNAUTHORIZED,
            Errors::InvalidApiKey {ip: _, path: _} => StatusCode::UNAUTHORIZED,
            Errors::InvalidDataGiven => StatusCode::BAD_REQUEST,
            Errors::AlreadyPaused {id: _} => StatusCode::CONFLICT,
            Errors::NotPaused {id: _} => StatusCode::CONFLICT,
            Errors::NoAgentToken {ip: _, path: _} => StatusCode::UNAUTHORIZED,
            Errors::InvalidAgentToken {ip: _, path: _} => StatusCode::UNAUTHORIZED,
            Errors::AgentNotFound {id: _} => StatusCode::NOT_FOUND,
            Errors::AgentMacNotFound {mac: _} => StatusCode::NOT_FOUND,
            Errors::DBLoadTableError {table: _, e: _} => StatusCode::INTERNAL_SERVER_ERROR,
            Errors::DBLoadRowError {table: _, row: _, e: _} => StatusCode::INTERNAL_SERVER_ERROR,
            Errors::DBInsertError {table: _, e:_} => StatusCode::INTERNAL_SERVER_ERROR,
            Errors::AgentAlreadyExists {mac: _} => StatusCode::CONFLICT,
            Errors::DBDeleteError {table: _, e: _} => StatusCode::INTERNAL_SERVER_ERROR,
            Errors::DBUpdateError {table: _, value: _, e: _} => StatusCode::INTERNAL_SERVER_ERROR,
            Errors::EntryAlreadyExists {id: _} => StatusCode::CONFLICT,
            Errors::Unknown {e: _} => StatusCode::INTERNAL_SERVER_ERROR
        }
    }
}

use helpers::logger::{Logger, LoggerMode};

pub trait LogAndReturn<T> {
    fn runtime_log_and_return_status(self, logger: &Logger) -> Result<T, StatusCode>;

    fn db_log_and_return(self, logger: &Logger) -> Result<T, Errors>;

    fn runtime_log_and_return_anyhow(self, logger: &Logger) -> Result<T, anyhow::Error>;

    fn runtime_log(self, logger: &Logger) -> Result<T, Errors>;
}

impl<T> LogAndReturn<T> for Result<T, Errors> {
    fn runtime_log_and_return_status(self, logger: &Logger) -> Result<T, StatusCode> {
        self.map_err(|e| {
            logger.runtime_log(&e.to_string(), LoggerMode::Warn);
            e.to_status_code()
        })
    }

    fn db_log_and_return(self, logger: &Logger) -> Result<T, Errors> {
        self.map_err(|e| {
            logger.db_log(&e.to_string(), LoggerMode::Warn);
            e
        })
    }

    fn runtime_log_and_return_anyhow(self, logger: &Logger) -> Result<T, anyhow::Error> {
        self.map_err(|e| {
            logger.runtime_log(&e.to_string(), LoggerMode::Warn);
            anyhow::Error::new(e)
        })
    }

    fn runtime_log(self, logger: &Logger) -> Result<T, Errors> {
        self.map_err(|e| {
            logger.runtime_log(&e.to_string(), LoggerMode::Warn);
            e
        })
    }
}
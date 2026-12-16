use std::fs;
use std::fs::{OpenOptions};
use std::path::{PathBuf};
use std::io::Write;
use std::sync::Mutex;

pub struct Logger {
    pub runtime_log: PathBuf,
    pub monitor_log_dir: PathBuf,
    pub db_log: PathBuf,
    pub access_log: PathBuf,
    pub write_lock: Mutex<()>
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, PartialOrd, Ord)]
pub enum LoggerMode {
    Debug,
    Warn,
    Info,
    Error
}

impl LoggerMode {
    /// Convert mode to log text:
    /// Debug -> "DEBUG", Warn -> "WARN", Info -> "INFO", Error -> "ERROR"
    pub fn as_string(&self) -> String {
        match self {
            LoggerMode::Debug => "DEBUG".to_string(),
            LoggerMode::Warn => "WARN".to_string(),
            LoggerMode::Info => "INFO".to_string(),
            LoggerMode::Error => "ERROR".to_string(),
        }
    }
}

impl Logger {

    /// Write to runtime.log:
    /// 1. Write line to runtime log
    /// 2. Error -> print to stderr (no panic)
    pub fn runtime_log(&self, message: &str, mode: LoggerMode) {
        if let Err(e) = self.write_line(message, None, mode) {
            eprintln!("logger: could not write to {}: {e}", self.runtime_log.display());
        }
    }

    /// Write to a monitor log file:
    /// 1. Create monitor log directory if it doesn't exist (error -> panic)
    /// 2. Join monitor_log_dir + log_file
    /// 3. Write line to this file
    /// 4. Error -> print to stderr
    pub fn monitor_log(&self, message: &str, log_file: &String, mode: LoggerMode) {
        if ! self.monitor_log_dir.exists() {
            fs::create_dir_all(self.monitor_log_dir.clone()).map_err(|e| e.to_string()).unwrap();
        }

        let file = self.monitor_log_dir.join(log_file);

        if let Err(e) = self.write_line(message, Some(file.clone()), mode) {
            eprintln!("logger: could not write to {}: {e}", file.display());
        }
    }

    /// Write to db.log:
    /// 1. Write line to db log
    /// 2. Error -> print to stderr
    pub fn db_log(&self, message: &str, mode: LoggerMode) {
        if let Err(e) = self.write_line(message, Some(self.db_log.clone()), mode) {
            eprintln!("logger: could not write to {}: {e}", self.db_log.display())
        }
    }

    /// Write to access.log:
    /// 1. Write line to access log
    /// 2. Error -> print to stderr
    pub fn access_log(&self, message: &str, mode: LoggerMode) {
        if let Err(e) = self.write_line(message, Some(self.access_log.clone()), mode) {
            eprintln!("logger: could not write to {}: {e}", self.access_log.display())
        }
    }

    /// Write one log line:
    /// 1. Lock write_lock (poisoned -> use it anyway), only one write at a time
    /// 2. Build line "YYYY-MM-DD HH:MM:SS | [MODE]: message"
    /// 3. Create directory of runtime.log if it doesn't exist (only this directory, not the one of the target file)
    /// 4. Target = given file, else runtime.log
    /// 5. Open file (create if missing, append)
    /// 6. Write line (error -> return io error)
    fn write_line(&self, message: &str, log_file: Option<PathBuf>, mode: LoggerMode) -> std::io::Result<()> {
        let _guard = self.write_lock.lock().unwrap_or_else(|e| e.into_inner());

        let date = chrono::Local::now().format("%Y-%m-%d %H:%M:%S");
        let line = format!("{date} | [{}]: {message}\n", mode.as_string());

        if let Some(dir) = self.runtime_log.parent() {
            if !dir.as_os_str().is_empty() {
                fs::create_dir_all(dir)?;
            }
        }

        let target = log_file.unwrap_or_else(|| self.runtime_log.clone());

        let mut file = OpenOptions::new()
            .create(true)
            .append(true)
            .open(target)?;

        file.write_all(line.as_bytes())
    }

    /// Create logger:
    /// 1. Create write_lock
    /// 2. Return Logger with all log paths
    pub fn new(runtime_log: PathBuf, monitor_log_dir: PathBuf, db_log: PathBuf, access_log: PathBuf) -> Self{
        let mutex = Mutex::new(());
        Logger {runtime_log,  monitor_log_dir, db_log, write_lock: mutex, access_log }
    }
}
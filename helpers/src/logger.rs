use std::fs;
use std::fs::{OpenOptions};
use std::path::{PathBuf};
use std::io::Write;

pub struct Logger {
    pub path: PathBuf,
    pub monitor_log_dir: PathBuf,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, PartialOrd, Ord)]
pub enum LoggerMode {
    Debug,
    Warn,
    Info,
    Error
}

impl LoggerMode {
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

    pub fn runtime_log(&self, message: &str, mode: LoggerMode) {
        if let Err(e) = self.write_line(message, None, mode) {
            eprintln!("logger: could not write to {}: {e}", self.path.display());
        }
    }

    pub fn monitor_log(&self, message: &str, log_file: &String, mode: LoggerMode) {
        if ! self.monitor_log_dir.exists() {
            fs::create_dir_all(self.monitor_log_dir.clone()).map_err(|e| e.to_string()).unwrap();
        }

        let file = self.monitor_log_dir.join(log_file);

        if let Err(e) = self.write_line(message, Some(file.clone()), mode) {
            eprintln!("logger: could not write to {}: {e}", file.display());
        }
    }

    fn write_line(&self, message: &str, log_file: Option<PathBuf>, mode: LoggerMode) -> std::io::Result<()> {
        let date = chrono::Local::now().format("%Y-%m-%d %H:%M:%S");
        let line = format!("{date} | [{}]: {message}", mode.as_string());

        if let Some(dir) = self.path.parent() {
            if !dir.as_os_str().is_empty() {
                fs::create_dir_all(dir)?;
            }
        }

        let target = log_file.unwrap_or_else(|| self.path.clone());

        let mut file = OpenOptions::new()
            .create(true)
            .append(true)
            .open(target)?;

        writeln!(file, "{}", line)

    }

    pub fn new(path: PathBuf, monitor_log_dir: PathBuf) -> Self{
        Logger {path,  monitor_log_dir}
    }
}
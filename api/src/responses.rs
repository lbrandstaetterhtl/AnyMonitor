use serde::Serialize;

#[derive(Serialize)]
pub struct ProcessInfo {
    pub pid: u32,
    pub name: String,
    pub memory_mb: f64,
    pub cpu_usage_percent: f32
}

#[derive(Serialize)]
#[serde(rename_all = "lowercase")]
pub struct StatusResponse {
    pub uptime_sec: u64,
    pub process: Option<ProcessInfo>,
    pub running_loops: usize,
    pub registered_agents: usize,
    pub monitor_entries: usize,
    pub registered_clients: usize
}
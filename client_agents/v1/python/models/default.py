from enum import IntEnum, auto

AGENT_VERSION = "0.0.1"

class AgentSettings(IntEnum):
    DEFAULT_INTERVAL = auto()
    DEFAULT_TIMEOUT_MS = auto()
   

DEFAULT_AGENT_SETTINGS = {
    AgentSettings.DEFAULT_INTERVAL : 10,
    AgentSettings.DEFAULT_TIMEOUT_MS : 5000
}



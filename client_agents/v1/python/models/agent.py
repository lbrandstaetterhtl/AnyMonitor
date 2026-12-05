from dataclasses import dataclass, asdict

from .default import DEFAULT_AGENT_SETTINGS, AgentSettings


@dataclass
class AgentAuth:
    agent_id : str
    agent_token : str
    agent_mac : str

    is_monitor_started: bool = False

    def to_dict(self):
        return asdict(self)


@dataclass
class AgentConfig:
    hostname: str

    interval: int = DEFAULT_AGENT_SETTINGS.get(AgentSettings.DEFAULT_INTERVAL)
    timeout_ms: int =  DEFAULT_AGENT_SETTINGS.get(AgentSettings.DEFAULT_TIMEOUT_MS)

    logging: bool = True

    def to_dict(self):
        return asdict(self)
    


@dataclass
class Agent:
    agent_version: str
    agent_auth: AgentAuth
    agent_config: AgentConfig 


    def to_dict(self):
        class_as_dict = asdict(self)

        class_as_dict["agent_auth"] = self.agent_auth.to_dict()
        class_as_dict["agent_config"] = self.agent_config.to_dict()

        return class_as_dict

    @classmethod
    def from_dict(cls, data: dict) -> "Agent":
        return cls(
            agent_version=data["agent_version"],
            agent_auth=AgentAuth(**data["agent_auth"]),
            agent_config=AgentConfig(**data["agent_config"])
        )



@dataclass
class BasicConfig:
    host: str
    port: int
    server_api_key : str

    config_file : str

    agent : Agent | None = None

    is_registered: bool = False

    def to_dict(self):
        class_as_dict = asdict(self)
        
        if self.agent != None:
            class_as_dict["agent"] = self.agent.to_dict()

        return class_as_dict

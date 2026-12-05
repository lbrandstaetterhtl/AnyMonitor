from dataclasses import dataclass, asdict, field


@dataclass
class RegisterBody: 
    hostname: str
    token: str
    mac : str

    def to_dict(self):
        return asdict(self)

@dataclass
class StartBody:
    interval_sec: int 
    timeout_ms : int
    logging: bool 
    strategy : dict = field(default_factory=dict)

    def to_dict(self):
        return asdict(self)



@dataclass
class HeartbeatBody:
    id : str
    mac : str
    uptime : int
    agent_version : str

    def to_dict(self):
        return asdict(self)
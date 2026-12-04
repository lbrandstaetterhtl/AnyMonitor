import json

import argparse

import inspect
import os


import urllib.request
import urllib.error

from datetime import datetime
from dataclasses import dataclass, field, fields, asdict

import socket
import uuid

import time
import ctypes
import sys


AGENT_VERSION = "0.0.2"

REGISTER_RESOURCE = "/agent/register"
MONITOR_START_RESOURCE = "/monitor/start"
HEARTBEAT_RESOURCE = "/agent/heartbeat"

CONTENT_TYPE = "application/json"

DEFAULT_CONFIG_FILE: str = "service_agent_config.json"
DEFAULT_LOG_FILE: str = "service_agent.log"

DEFAULT_INTERVAL: int = 10
DEFAULT_TIMEOUT_MS: int = 5000

SERVER_TIMEOUT: int = 10




CRITICAL_KEYS = ["x-api-key", "x-agent-token", "token"]

if os.name == "nt":
    _get_tick_count = ctypes.windll.kernel32.GetTickCount64
    _get_tick_count.restype = ctypes.c_uint64
    _get_tick_count.argtypes = []


@dataclass
class AgentConfig:
    id: str
    token: str
    mac: str
    hostname: str
    interval: int
    timeout_ms: int
    agent_version: str = AGENT_VERSION
    is_started: bool = False


@dataclass
class BasicConfig:
    host: str
    port: int
    server_api_key: str

    config_file: str
    log_file: str

    agent_config: AgentConfig | None = field(default_factory=lambda: None)

    log_heartbeats: bool = False



def save_agent_config(config_file: str, agent_config: AgentConfig) -> None:
    tmp_file: str = f"{config_file}.tmp"
    with open(tmp_file, "w", encoding="utf-8") as f:
        json.dump(asdict(agent_config), f, indent=4)

    os.replace(tmp_file, config_file)

def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="AnyMonitor Service Agent")

    parser.add_argument("--host", type=str, default="http://localhost")
    parser.add_argument("--port", type=int, default=8000)
    parser.add_argument("--server_api_key", type=str, default="abc")

    parser.add_argument("--config_file", type=str, default=DEFAULT_CONFIG_FILE)
    parser.add_argument("--log_file", type=str, default=DEFAULT_LOG_FILE)

    parser.add_argument("--delete_agent", action="store_true", help="Calls /delete endpoint on server")
    parser.add_argument("--log_heartbeats", action="store_true")

    return parser.parse_args()

def get_uptime() -> int:
    os_name = os.name

    if os_name == "nt":
        return _get_tick_count() // 1000
    
    elif os_name == "posix":
        with open("/proc/uptime", "r") as file:
            return int(file.read().split()[0].split(".")[0])

    else:
        raise NotImplementedError(f"Unsupported operating system '{os_name}'")

def get_mac_address() -> str:
    return str(uuid.getnode())

def generate_token() -> str:
    uid: str = str(uuid.uuid4())
    mac: str = get_mac_address()
    token: str = f"{uid}{mac}"
    return token

def get_hostname() -> str:
    return socket.gethostname()

def log(message: str, log_file: str | None) -> None:
    now = datetime.now()
    timestamp = now.strftime("%Y-%m-%d %H:%M:%S")

    caller = inspect.currentframe().f_back.f_code.co_name

    log_entry = f"[{timestamp}] {caller}: {message}\n"

    print(log_entry.strip())

    try:
        if log_file is not None:
            with open(log_file, "a") as file:
                file.write(log_entry)

    except (OSError, UnicodeError) as e:
        print(f"Logging failed: {e}", file=sys.stderr)

def validate_args(args: argparse.Namespace) -> bool:
    if not args.host.startswith("http://") and not args.host.startswith("https://"):
        log(f"Invalid host: {args.host}. Must start with 'http://' or 'https://'.", args.log_file)
        return False

    if not (1 <= args.port <= 65535):
        log(f"Invalid port: {args.port}. Must be between 1 and 65535.", args.log_file)
        return False

    if not args.server_api_key:
        log("Server API key is required.", args.log_file)
        return False

    return True

def send_request(url: str, payload: dict, headers: dict, method: str = "POST", log_file: str | None = None) -> tuple[int, str]:
    request = urllib.request.Request(
        url, 
        data=json.dumps(payload).encode("utf-8"), 
        headers=headers, 
        method=method)

    with urllib.request.urlopen(request, timeout=SERVER_TIMEOUT) as response:
        response_data = json.loads(
            response.read().decode("utf-8")
        )

        if not isinstance(response_data, dict):
            raise ValueError(f"Invalid server response. Response isn't a dict. Gotten response: {response_data}")

        code = response.getcode()
    

        if log_file is not None:
            log(f"OK {code} | Server message : {response_data.get("message", "Unknown")}", log_file)

        return (code, response_data)

def censor_critical_keys(dictionary: dict) -> dict:
    cpy = dictionary.copy()
    for key in cpy.keys():
        if not key in CRITICAL_KEYS:
            continue
        cpy[key] = "xxxCensoredxxx"

    return cpy

def is_valid_agent_config(dictionary: dict, log_file: str, config_file: str = "unknown") -> bool:
    expected_fields = {
            field.name: field
            for field in fields(AgentConfig)
            if field.init
        }

    for key in dictionary:
               if key not in expected_fields:
                   log(f"Got unexpected field '{key}'. Config is invalid. Read from file {config_file}", log_file)
                   return False
       
    for name in expected_fields:
        if name not in dictionary:
            log(f"Missing key '{name}'. Config is invalid. Read from file {config_file}", log_file)
            return False

        value = dictionary[name]
        expected_type = expected_fields[name].type

        if type(value) is not expected_type:
            log(f"Invalid type for '{name}'. Expected type '{expected_type}', got '{type(value)}'", log_file)
            return False

    for name in ("id", "token", "mac", "hostname"):
        if not dictionary[name].strip():
            log(f"Empty field '{name}'", log_file)
            return False

    if not 1 <= dictionary["interval"] <= 3600:
        log("Invalid interval", log_file)
        return False

    if not 1 <= dictionary["timeout_ms"] <= 600000:
        log("Invalid timeout", log_file)
        return False
    
    return True

def register(basic_config: BasicConfig) -> AgentConfig | None:
    register_url = f"{basic_config.host}:{basic_config.port}{REGISTER_RESOURCE}"

    hostname: str = get_hostname()
    mac: str = get_mac_address()
    token: str = generate_token()

    register_payload = {
        "hostname" : hostname,
        "token" : token,
        "mac" : mac
    }

    register_headers = {"Content-Type" : CONTENT_TYPE, "x-api-key" : basic_config.server_api_key}

    try:
        code, register_data = send_request(register_url, register_payload, headers=register_headers, log_file=basic_config.log_file)
        id = register_data.get("id", None)

        if not isinstance(id, str) or not id.strip():
            log(f"Failed to get id from register server response. Gotten server response: '{register_data}'", basic_config.log_file)
            return None

    except urllib.error.HTTPError as e:
        log(f"{e.code} - {e.reason} | {REGISTER_RESOURCE} : Failed to register: Used headers: {censor_critical_keys(register_headers)}. Used body: {censor_critical_keys(register_payload)}", basic_config.log_file)
        return None

    except (urllib.error.URLError, OSError) as e:
        log(f"{REGISTER_RESOURCE} : Connection failed: {e}", basic_config.log_file)
        return None


   
        



    agent_config = AgentConfig(
        hostname=hostname,
        mac=mac,
        token=token,
        id=id,
        timeout_ms=DEFAULT_TIMEOUT_MS,
        interval=DEFAULT_INTERVAL,
        agent_version=AGENT_VERSION
    )

    return agent_config

def start(basic_config: BasicConfig) -> bool:
    monitor_start_url = f"{basic_config.host}:{basic_config.port}{MONITOR_START_RESOURCE}"
    
    start_payload = {
        "strategy" : { "heartbeat" : {"mac" : basic_config.agent_config.mac}},
        "interval_sec" : DEFAULT_INTERVAL,
        "timeout_ms" : DEFAULT_TIMEOUT_MS,
        "logging" : True
    }
    start_headers = {"Content-Type" : CONTENT_TYPE, "x-api-key" : basic_config.server_api_key}


    try:
        start_code, start_data = send_request(monitor_start_url, start_payload, headers=start_headers, log_file=basic_config.log_file)

    except urllib.error.HTTPError as e:
        if e.code == 409:
            log(f"409 - {e.reason} | {MONITOR_START_RESOURCE} : Monitoring is already started", basic_config.agent_config)
            return True
        log(f"{e.code} - {e.reason} | {MONITOR_START_RESOURCE} : Failed to start monitor: Used headers: {censor_critical_keys(start_headers)}. Used body: {censor_critical_keys(start_payload)}", basic_config.log_file)
        return False

    except (urllib.error.URLError, OSError) as e:
        log(f"{MONITOR_START_RESOURCE} : Connection failed: {e}", basic_config.log_file)
        return False

    return True

def prepare_agent(basic_config: BasicConfig) -> AgentConfig | None:
    if (
        os.path.exists(basic_config.config_file)
        and not os.path.isfile(basic_config.config_file)
        ):
        log(f"Given config 'file' '{basic_config.config_file}' is not a file. Changing config file to default config file '{DEFAULT_CONFIG_FILE}'", basic_config.log_file)
        basic_config.config_file = DEFAULT_CONFIG_FILE

    if not os.path.exists(basic_config.config_file):
        log(f"Given file doesn't exist, creating new config file {basic_config.config_file}", basic_config.log_file)
        agent_config = register(basic_config)

        if agent_config is not None:
            save_agent_config(basic_config.config_file, agent_config)    
        
        return agent_config

    with open(basic_config.config_file, "r", encoding="utf-8") as f:
        dictionary_data:dict = json.load(f)

    if not isinstance(dictionary_data, dict):
        log(f"JSON root must be a dictionary. Gotten config was: {dictionary_data}. Read from file {basic_config.config_file}", basic_config.log_file)
        return None
    

    if not is_valid_agent_config(dictionary_data, basic_config.log_file, basic_config.config_file):
        return None
   
    dictionary_data["agent_version"] = AGENT_VERSION

    return AgentConfig(**dictionary_data)

def heartbeat_loop(basic_config: BasicConfig) -> None:
    heartbeat_payload = {
        "id" : basic_config.agent_config.id,
        "mac" : basic_config.agent_config.mac,
        "uptime" : get_uptime(),
        "agent_version" : basic_config.agent_config.agent_version
    }
    endpoint = f"{basic_config.host}:{basic_config.port}{HEARTBEAT_RESOURCE}"

    heartbeat_headers = {
                    "Content-Type": "application/json",
                    "x-agent-token": basic_config.agent_config.token,
                    "x-api-key" : basic_config.server_api_key
                }

    while True:
        
        try:
            started = time.monotonic()
            heartbeat_payload["uptime"] = get_uptime()

            code, data = send_request(
                url=endpoint,
                payload=heartbeat_payload,
                headers=heartbeat_headers,
                log_file=basic_config.log_file if basic_config.log_heartbeats else None
            )

        
        except urllib.error.HTTPError as e:
            if 500 <= e.code <= 599 or e.code in (408, 429):
                log(f"500 - {e.reason} | {HEARTBEAT_RESOURCE} : Trying againg on next interval.", basic_config.log_file)
    
              
            else:
                log(f"{e.code} - {e.reason} | {HEARTBEAT_RESOURCE} : Failed to send heartbeat: Used headers: {censor_critical_keys(heartbeat_headers)}. Used body: {censor_critical_keys(heartbeat_payload)}", basic_config.log_file)
                return e.code
            
        except (urllib.error.URLError, OSError) as e:
            log(f"Connection failed: {e}", basic_config.log_file)  

        except (ValueError, UnicodeError) as e:
            log(f"Invalid server response: {e}", basic_config.log_file)  


        elapsed = time.monotonic() - started
        time.sleep(max(0.0, basic_config.agent_config.interval - elapsed))
        
        
        




def main() -> int:
    
    args: argparse.Namespace = parse_args()


    if not validate_args(args):
        log("Argument validation failed. Exiting.", args.log_file)
        return 1
    try:
        
        basic_config = BasicConfig(
            host=args.host,
            port=args.port,
            server_api_key=args.server_api_key,
            config_file=os.path.abspath(args.config_file),
            log_file=os.path.abspath(args.log_file),
            agent_config=None,
        )

        if args.delete_agent:
            log("Delete is not implemented yet", basic_config.log_file)
            return 123

        if args.log_heartbeats:
            basic_config.log_heartbeats = True



        trys: int = 0
        max_trys: int = 3
        retry_wait_time: int = 10

    
        while trys < max_trys:
            basic_config.agent_config = prepare_agent(basic_config)

            if basic_config.agent_config == None:
                log(f"Failed to get agent config. Try {trys} / {max_trys}. Retrying in {retry_wait_time} seconds", basic_config.log_file)
                trys += 1
                time.sleep(retry_wait_time)

            else:
                log("Successfully loaded agent config!", basic_config.log_file)
                break

        if basic_config.agent_config == None:
            log(f"Agent was unable to get a valid agent config. Exiting", basic_config.log_file)
            return 1

        if not basic_config.agent_config.is_started:
            trys = 0
            while trys < max_trys:
                if not start(basic_config):
                    trys += 1
                    log(f"Failed to start monitor on server. Try {trys} / {max_trys}. Retrying in {retry_wait_time} seconds", basic_config.log_file)
                    time.sleep(retry_wait_time)

                else:
                    log(f"Successfully started monitor on server", basic_config.log_file)
                    basic_config.agent_config.is_started = True
                    save_agent_config(basic_config.config_file, basic_config.agent_config)
                    break

        if basic_config.agent_config.is_started == False:
            log(f"Agent monitoring isn't started on server. Exiting", basic_config.log_file)
            return 1

        
        return heartbeat_loop(basic_config)


    except json.JSONDecodeError:
        log(f"Error decoding json object. Opened json file {basic_config.config_file}", basic_config.log_file)
        return 2

    except KeyboardInterrupt:
        log(f"Heartbeat was closed by user!", basic_config.log_file)
        return 0
    
    except Exception as e:
        log(f"Unexpected error has occured. Error {e}", basic_config.log_file)
        return 99

    

    

if __name__ == "__main__":
    raise SystemExit(main())
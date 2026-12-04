import urllib.request

import json

import socket
import os
import uuid
import time
import subprocess

HOST: str = "http://localhost"
PORT: int = 8000

API_KEY: str = "abc"

AGENT_CONFIG_FILE: str = "service_agent_config.json"

MAX_ID_RETRIES: int = 3

HEARTBEAT_INTERVAL: int = 10  # seconds
HEARTBEAT_TIMEOUT_MS: int = 5000  



def get_mac_address() -> str:
    return str(uuid.getnode())

MAC_ADDRESS: str = get_mac_address()

def generate_token() -> str:
    uid: str = str(uuid.uuid4())
    mac: str = MAC_ADDRESS
    token: str = f"{uid}{mac}"
    return token


def get_local_ip() -> str:
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as sock:
        return "127.0.0.1"

def get_hostname() -> str:
    return socket.gethostname()


def load_config(file_path: str) -> dict:
    try:
        with open(file_path, "r") as file:
                config = json.load(file)
        return config
    
    except FileNotFoundError:
        print(f"Config file not found: {file_path}")
        return {}
    except json.JSONDecodeError:
        print(f"Invalid JSON in config file: {file_path}")
        return {}


def heartbeat_start(host: str, port: int, api_key: str) -> bool:
    heartbeat_start_url: str = f"{host}:{port}/monitor/start"
    headers = {
        "Content-Type": "application/json",
        "x-api-key": api_key
    }
    payload = {
        "strategy" : { "heartbeat" : { "mac" : MAC_ADDRESS} },
        "interval_sec" : HEARTBEAT_INTERVAL,
        "timeout_ms" : HEARTBEAT_TIMEOUT_MS,
        "logging" : True
    }

    start_request = urllib.request.Request(
        heartbeat_start_url,
        data=json.dumps(payload).encode("utf-8"),
        headers=headers,
        method="POST"
    )
    try:
        with urllib.request.urlopen(start_request) as response:
            response_data_json = response.read().decode("utf-8")
            response_data = json.loads(response_data_json)

            print(f"Heartbeat start response: {response_data}")
            return True

    except json.JSONDecodeError as e:
            print(f"JSON Decode Error: {e.msg}")
            return (None, None)

    
    except urllib.error.HTTPError as e:
        print(f"HTTP Error: {e.code} - {e.reason}")
        return (None, None)


    except urllib.error.URLError as e:
        print(f"Server nicht erreichbar: {e.reason}")
        return (None, None)


def register(host: str, port: int, api_key: str) -> tuple[str, str] :
    register_url: str = f"{host}:{port}/agent/register"

    headers = {
        "Content-Type": "application/json",
        "x-api-key": api_key
    }

    payload = {
        "hostname" : get_hostname(),
        "token" : generate_token(),
        "mac" : MAC_ADDRESS,
    }

    payload_json = json.dumps(payload)

    request = urllib.request.Request(
        register_url,
        data=payload_json.encode("utf-8"),
        headers=headers,
        method="POST"
    )
    try:
        with urllib.request.urlopen(request) as response:
            response_data_json = response.read().decode("utf-8")
            response_data = json.loads(response_data_json)

            id: uuid.UUID = response_data.get("id")

        token = payload.get("token", "")

        if not token:
            print("Token not found in payload.")
            return (None, None)

        return (str(id), token)

    except json.JSONDecodeError as e:
        print(f"JSON Decode Error: {e.msg}")
        return (None, None)

    except urllib.error.HTTPError as e:
        print(f"HTTP Error: {e.code} - {e.reason}")
        return (None, None)

    except urllib.error.URLError as e:
        print(f"Server nicht erreichbar: {e.reason}")
        return (None, None)



def get_uptime() -> int:
    uptime = 0
    if os.name == "posix":
        command = ["cat", "/proc/uptime"]
        result = subprocess.check_output(command, text=True)
        uptime = int(result.split()[0])

    elif os.name == "nt":
        command = [
            "powershell.exe",
            "-NoProfile",
            "-NonInteractive",
            "-Command",
            "((Get-Date) - (Get-CimInstance Win32_OperatingSystem).LastBootUpTime).TotalSeconds"
        ]
        result = subprocess.check_output(command, text=True)
        uptime = int(float(result.strip().replace(",", ".")))

    return uptime





def hearbeat(host: str, port: int, agent_token: str, id: str, mac: str) -> None:
    heartbeat_url: str = f"{host}:{port}/agent/heartbeat"

    headers = {
        "Content-Type": "application/json",
        "x-agent-token": agent_token,
        "x-api-key": API_KEY
    }

    payload = {
                "id": id,
                "mac": mac,
                "uptime": get_uptime(),
                "agent_version": "0.0.1"
            }


    while True:

        payload["uptime"] = get_uptime()

        payload_json = json.dumps(payload)

        request = urllib.request.Request(
            heartbeat_url,
            data=payload_json.encode("utf-8"),
            headers=headers,
            method="POST"
        )
        try:
            with urllib.request.urlopen(request) as response:
                response_data_json = response.read().decode("utf-8")
                response_data = json.loads(response_data_json)

                print(f"Heartbeat sent successfully. Response: {response_data}")

        except urllib.error.HTTPError as e:
            print(f"HTTP Error: {e.code} - {e.reason}")

        except urllib.error.URLError as e:
            print(f"Server nicht erreichbar: {e.reason}")

        time.sleep(HEARTBEAT_INTERVAL)



def main():
    trys: int = 0
    id: str | None = None

    while trys < MAX_ID_RETRIES:
        if not os.path.exists(AGENT_CONFIG_FILE):
            id, token = register(HOST, PORT, API_KEY)
            if id is None or token is None:
                print("Failed to register agent. Exiting.")
                trys += 1
                continue

            heartbeat_start(HOST, PORT, API_KEY)
        

            with open(AGENT_CONFIG_FILE, "w") as file:
                config = {
                    "id" : id,
                    "token" : token,
                    "mac" : MAC_ADDRESS
                }
                json.dump(config, file, indent=4)
            break
        else: break



    agent_config: dict = load_config(AGENT_CONFIG_FILE)
    if not agent_config:
        print("Failed to load agent configuration. Exiting.")
        return

    id: str = agent_config.get("id", "")
    agent_token: str = agent_config.get("token", "")
    mac: str = agent_config.get("mac", "")

    hearbeat(
        HOST,
        PORT,
        agent_token,
        id,
        mac
    )

if __name__ == "__main__":
    main()
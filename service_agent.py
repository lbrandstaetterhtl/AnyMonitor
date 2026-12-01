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

def generate_token() -> str:
    uid: str = str(uuid.uuid4())
    mac: str = uuid.getnode()
    token: str = f"{uid}{mac}"
    return token


def get_local_ip() -> str:
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as sock:
        return "127.0.0.1"

def get_hostname() -> str:
    return socket.gethostname()


def load_config(file_path: str) -> dict:
    with open(file_path, "r") as file:
        config = json.load(file)
    return config




def generate_default_config() -> dict:
    ip_adress: str = get_local_ip()
    hostname: str = get_hostname()
    token: str = generate_token()

    payload = {
        "hostname": hostname,
        "token": token,
        "monitor_req": {
            "target": ip_adress,
            "strategy": "heartbeat",
            "interval_sec": 10,
            "timeout_ms": 5000,
            "logging": True
        }
    }
    return payload




def register(host: str, port: int, api_key: str) -> bool :
    register_url: str = f"{host}:{port}/agent/register"

    headers = {
        "Content-Type": "application/json",
        "x-api-key": api_key
    }

    payload = generate_default_config()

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

        complete_config: dict = {
            "id": str(id),
            "register" : payload
        }

        with open(AGENT_CONFIG_FILE, "w") as file:
            json.dump(complete_config, file, indent=4)

        return True

    except json.JSONDecodeError as e:
        print(f"JSON Decode Error: {e.msg}")
        return False

    except urllib.error.HTTPError as e:
        print(f"HTTP Error: {e.code} - {e.reason}")
        return False

    except urllib.error.URLError as e:
        print(f"Server nicht erreichbar: {e.reason}")
        return False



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



def hearbeat(host: str, port: int, agent_token: str, interval: int, id: str) -> None:
    heartbeat_url: str = f"{host}:{port}/agent/heartbeat"

    headers = {
        "Content-Type": "application/json",
        "x-agent-token": agent_token
    }

    while True:

        payload = {
            "id": id,
            "uptime": get_uptime(),
            "agent_version": "0.0.1"
        }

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




        time.sleep(interval)



def main():
    trys: int = 0
    id: str | None = None
    while trys < MAX_ID_RETRIES:

        if not os.path.exists(AGENT_CONFIG_FILE):
            if not register(HOST, PORT, API_KEY):
                print("Failed to register agent. Exiting.")
                return

        AGENT_CONFIG = load_config(AGENT_CONFIG_FILE)

        agent_token = AGENT_CONFIG.get("register", {}).get("token")
        interval = AGENT_CONFIG.get("register", {}).get("monitor_req", {}).get("interval_sec", 10)

        id = AGENT_CONFIG.get("id", None)
        if id is not None:
            break

    if id is None:
        print(f"Failed to retrieve agent ID after {MAX_ID_RETRIES} attempts. Exiting.")
        return


    hearbeat(
        HOST,
        PORT,
        agent_token,
        interval,
        id
    )

if __name__ == "__main__":
    main()
import ctypes
import os

import uuid
import socket

OS_NAME = os.name

if OS_NAME == "nt":
    _get_tick_count = ctypes.windll.kernel32.GetTickCount64
    _get_tick_count.restype = ctypes.c_uint64
    _get_tick_count.argtypes = []

    def get_uptime() -> int:
        return _get_tick_count() // 1000

elif OS_NAME == "posix":
    def get_uptime() -> int:
        with open("/proc/uptime", "r") as file:
            return int(file.read().split()[0].split(".")[0])

else:
    raise NotImplementedError(f"Unsupported operating system '{OS_NAME}'")



def get_mac_address() -> str:
    mac = f"{uuid.getnode():012x}"
    return ":".join(mac[i:i + 2] for i in range(0, 12, 2))


def generate_token() -> str:
    uid: str = str(uuid.uuid4())
    mac: str = get_mac_address()
    token: str = f"{uid}{mac}"
    return token


def get_hostname() -> str:
    return socket.gethostname()
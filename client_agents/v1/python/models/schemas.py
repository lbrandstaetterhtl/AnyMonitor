from enum import Enum
import os

ROOT_DIRECTORY = os.path.abspath(
    os.path.join(os.path.dirname(__file__), "../..")
)

PROTOCOL_FOLDER = os.path.join(ROOT_DIRECTORY, "protocol")



class SchemaPath(Enum):

    REGISTER = "api/register.schema.json"
    START = "api/start.schema.json"
    HEARTBEAT = "api/heartbeat.schema.json"

    AGENT_CONFIG = "config/agent_config.schema.json"
    BASIC_CONFIG = "config/basic_config.schema.json"


HEARTBEAT_JSON_SCHEMA_FILE =os.path.join(PROTOCOL_FOLDER, SchemaPath.HEARTBEAT.value )
START_JSON_SCHEMA_FILE =os.path.join(PROTOCOL_FOLDER, SchemaPath.START.value )
REGISTER_JSON_SCHEMA_FILE = os.path.join(PROTOCOL_FOLDER, SchemaPath.REGISTER.value )

BASIC_CONFIG_SCHEMA_FILE = os.path.join(PROTOCOL_FOLDER, SchemaPath.BASIC_CONFIG.value )
AGENT_JSON_SCHEMA_FILE = os.path.join(PROTOCOL_FOLDER, SchemaPath.AGENT_CONFIG.value )
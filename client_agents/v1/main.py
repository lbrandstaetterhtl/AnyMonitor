# Own Package improts
from python.models.default import AGENT_VERSION
from python.models import agent
from python.models.schemas import BASIC_CONFIG_SCHEMA_FILE, AGENT_JSON_SCHEMA_FILE

from python.utils import utils_json, utils_file
from python.utils.utils_logger import setup_logging, LogFormats

from python.utils.utils_http import InvalidResponseError, HTTP_ERROR_MESSAGES

from python import APIs


#Pip install imports
from jsonschema.exceptions import ValidationError, SchemaError


#Python default import
import argparse
import urllib.error
import logging
import json

logger = logging.getLogger(__name__)

def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="AnyMonitor Service Agent")

    parser.add_argument("--host", default="localhost", type=str)
    parser.add_argument("--port", default=8000, type=int)
    parser.add_argument("--server_api_key", default="abc", type=str)

    parser.add_argument("--config_file", default=f"agent_configV{AGENT_VERSION}.json", type=str)
    parser.add_argument("--log_file", default=f"agent_logV{AGENT_VERSION}.log", type=str)

    parser.add_argument("--debug", action="store_true")

    return parser.parse_args()




def validate_basic(args: argparse.Namespace) -> agent.BasicConfig:
    basic_config = agent.BasicConfig(
            host=args.host,
            port=args.port,
            server_api_key=args.server_api_key,
            config_file=args.config_file
        )
    basic_config.config_file = utils_file.prepare_file_path(basic_config.config_file)
    
    utils_json.validate_json_to_schema(basic_config.to_dict(), BASIC_CONFIG_SCHEMA_FILE)
    logger.debug("Basic configuration validated")


    if not utils_file.does_file_exist(basic_config.config_file):
        logger.info("No existing agent configuration found")

        APIs.register.register(basic_config)
        utils_json.write_json_file(basic_config.config_file, basic_config.agent.to_dict())

        logger.info("Agent configuration saved")

        return basic_config


    logger.info("Loading existing agent configuration")

    agent_dictionary:dict = utils_json.read_json_file(basic_config.config_file)
    utils_json.validate_json_to_schema(agent_dictionary, AGENT_JSON_SCHEMA_FILE)

    logger.info("Agent configuration successfully loaded")

    basic_config.agent = agent.Agent.from_dict(agent_dictionary)

    return basic_config





def main() -> int:
    phase = "Initializing"
    exit_code = 10
    try:
        args = parse_args()

        setup_logging(args.log_file, format_list=[
            LogFormats.DATE,
            LogFormats.LEVEL,
            LogFormats.FUNCNAME,
            LogFormats.MESSAGE
            ],
            level=logging.INFO if not args.debug else logging.DEBUG
        )

        logger.info(
            "Starting AnyMonitor Agent V%s",
            AGENT_VERSION
        )

        phase = "Configuration/Registration"
        exit_code = 1

    
        basic_config = validate_basic(args)

        phase = "Monitor start"
        exit_code = 2

        if not basic_config.agent.agent_auth.is_monitor_started:
            logger.debug("Monitor not started according to agent config")
            APIs.start_stop.start(basic_config)

            utils_json.write_json_file(
                basic_config.config_file,
                basic_config.agent.to_dict()
            )

        phase = "Heartbeat"
        exit_code = 3

        APIs.heartbeat.heartbeat_loop(basic_config)

    except urllib.error.HTTPError as e:

        message = HTTP_ERROR_MESSAGES.get(
            e.code, "HTTP error"
        )

        if phase == "Heartbeat" and e.code == 404:
            message = "Agent unknown or monitor not started"

        logger.error(
            "%s failed | HTTP %d | %s",
            phase, e.code, message
        )

        e.close()
        return exit_code

    except (urllib.error.URLError, TimeoutError):
        logger.error(
            "%s failed | Server connection failed",
            phase
        )
        return exit_code

    except ValidationError as e:
        logger.error(
            "%s | Validation failed at %s | Rule: %s",
            phase, e.json_path, e.validator
        )
        return exit_code

    except SchemaError:
        logger.error("Invalid JSON schema")
        return exit_code

    except json.JSONDecodeError:
        logger.error("%s | Invalid JSON", phase)
        return exit_code

    except InvalidResponseError as e:
        logger.error("%s | %s", phase, e)
        return exit_code

    except FileNotFoundError as e:
        logger.error("File not found: %s", e.filename)
        return exit_code

    except PermissionError as e:
        logger.error("Permission denied: %s", e.filename)
        return exit_code

    except OSError as e:
        logger.error("%s | I/O error: %s", phase, e.strerror)
        return exit_code

    except KeyboardInterrupt:
        logger.info("Agent stopped by user")
        return 0

    except Exception:
        logger.exception(
            "%s | Unexpected error", phase
        )
        return 99

    return 0
    


if __name__ == "__main__":
    raise SystemExit(main())
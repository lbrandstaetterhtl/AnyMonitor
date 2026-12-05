from ..models import agent
from ..models.default import AGENT_VERSION
from ..models.api_requests import StartBody
from ..models.schemas import START_JSON_SCHEMA_FILE

from ..utils import utils_http, utils_json, utils_host_data
import logging


logger = logging.getLogger(__name__)


def start(basic_config: agent.BasicConfig):
    logger.info("Starting monitor")
    start_schema = utils_json.read_json_file(START_JSON_SCHEMA_FILE)
        
    path = start_schema["properties"]["path"]["const"]

    method: str = "POST"

    start_url = utils_http.build_url(
            basic_config.host,
            path=path,
            port=basic_config.port
        )
    logger.debug("Start URL: %s", start_url)

    start_headers = {
        "Content-Type" : "application/json",
        "x-api-key" : basic_config.server_api_key
    }
    
    start_payload = StartBody(
        strategy={
            "heartbeat" : { "mac" : basic_config.agent.agent_auth.agent_mac }
        },
        interval_sec=basic_config.agent.agent_config.interval,
        timeout_ms=basic_config.agent.agent_config.timeout_ms,
        logging=basic_config.agent.agent_config.logging
    )

    utils_json.validate_json_to_schema(
        dictionary={
            "method" : method,
            "path" : path,
            "headers" : start_headers,
            "body" : start_payload.to_dict()

        },
        schema_file_path=START_JSON_SCHEMA_FILE
    )

    logger.debug("Start request successfully validated")

    start_request =  utils_http.build_request(
        start_url,
        method=method,
        headers=start_headers,
        payload_dict=start_payload.to_dict()
    )


    status, server_response= utils_http.send_http_json_request(start_request)
    logger.debug("Server responded with HTTP %d | Message: %s", status, server_response.get("message", ""))
    
    id = server_response.get("id")

    if id != basic_config.agent.agent_auth.agent_id:
        raise utils_http.InvalidResponseError(
            "Server returned an unexpected agent ID. ID didn't match with the ID saved in Agent"
        )

    basic_config.agent.agent_auth.is_monitor_started = True
    
    logger.info("Monitor successfully started")


def stop(basic_config: agent.BasicConfig):
    raise NotImplementedError("Stopping agent isn't implemented yet")
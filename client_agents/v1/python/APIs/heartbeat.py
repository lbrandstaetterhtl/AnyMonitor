from ..models import agent
from ..models.default import AGENT_VERSION
from ..models.api_requests import HeartbeatBody
from ..models.schemas import HEARTBEAT_JSON_SCHEMA_FILE

from ..utils import utils_http, utils_json
from ..utils.utils_host_data import get_uptime

import urllib.error
import time
import logging

logger = logging.getLogger(__name__)



def _loop(
        url: str,
        headers: dict, 
        payload: HeartbeatBody,
        interval: int
        ) -> None:
    logger.info("Starting heatbeat sending loop")
    heartbeat_headers = headers.copy()

    while True:
        started = time.monotonic()

        payload.uptime = get_uptime()

        heartbeat_request = utils_http.build_request(
            url=url,
            method="POST",
            payload_dict=payload.to_dict(),
            headers=heartbeat_headers
        )
        try:
            status, server_response = utils_http.send_http_json_request(heartbeat_request, timeout=min(5, interval / 2))

            if server_response.get("received") is not True:
                raise utils_http.InvalidResponseError(
                    "Heartbeat not acknowledged"
                )
            
            logger.debug("HTTP %d | Heartbeat successful", status)

        except urllib.error.HTTPError as e:
            if e.code in (408, 429) or 500 <= e.code <= 599:
                logger.warning(
                    "HTTP %d | Retrying next interval",
                    e.code
                )
                e.close()

            else:
                raise

        except (urllib.error.URLError, OSError):
            logger.warning(
                "Connection failed | Retrying next interval"
            )

        except utils_http.InvalidResponseError as e:
            logger.warning(
                "%s | Retrying next interval",
                e
            )

        elapsed = time.monotonic() - started
        time.sleep(max(0.0, interval - elapsed))






def heartbeat_loop(basic_config: agent.BasicConfig) -> None:

    logger.info("Starting heartbeat, preparing request")

    heartbeat_schema = utils_json.read_json_file(HEARTBEAT_JSON_SCHEMA_FILE)
            
    path = heartbeat_schema["properties"]["path"]["const"]

    method = "POST"

    heartbeat_url = utils_http.build_url(
            basic_config.host,
            path=path,
            port=basic_config.port
        )

    logger.debug("Heartbeat URL: %s", heartbeat_url)

    heartbeat_headers = {
        "Content-Type" : "application/json",
        "x-agent-token" : basic_config.agent.agent_auth.agent_token,
        "x-api-key" : basic_config.server_api_key
    }

    

    heartbeat_payload = HeartbeatBody(
        id=basic_config.agent.agent_auth.agent_id,
        mac=basic_config.agent.agent_auth.agent_mac,
        uptime=0,
        agent_version=AGENT_VERSION
    )

    utils_json.validate_json_to_schema(
        dictionary={
            "method" : method,
            "path" : path,
            "headers" : heartbeat_headers,
            "body" : heartbeat_payload.to_dict()

        },
        schema_file_path=HEARTBEAT_JSON_SCHEMA_FILE
    )

    logger.info("Heartbeat request successfully validated")

    _loop(
        heartbeat_url,
        heartbeat_headers,
        heartbeat_payload,
        basic_config.agent.agent_config.interval
    )


    





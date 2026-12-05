
from ..models import agent
from ..models.default import AGENT_VERSION
from ..models.api_requests import RegisterBody
from ..models.schemas import REGISTER_JSON_SCHEMA_FILE, AGENT_JSON_SCHEMA_FILE

from ..utils import utils_http, utils_json, utils_host_data
import logging

logger = logging.getLogger(__name__)



def register(basic_config: agent.BasicConfig) -> None:
    logger.info("Starting agent registration")

    register_schema = utils_json.read_json_file(REGISTER_JSON_SCHEMA_FILE)
    
    path = register_schema["properties"]["path"]["const"]

    method = "POST"

    register_url = utils_http.build_url(
        basic_config.host,
        path=path,
        port=basic_config.port
    )

    logger.debug("Registration URL: %s", register_url)

    hostname: str = utils_host_data.get_hostname()
    token: str = utils_host_data.generate_token()
    mac: str = utils_host_data.get_mac_address()


    register_headers = {
        "Content-Type" : "application/json",
        "x-api-key" : basic_config.server_api_key
    }

    register_payload = RegisterBody(
        hostname=hostname,
        token=token,
        mac=mac
    )


    utils_json.validate_json_to_schema(
            dictionary={
                "method" : method,
                "path" : path,
                "headers" : register_headers,
                "body" : register_payload.to_dict()
    
            },
            schema_file_path=REGISTER_JSON_SCHEMA_FILE
        )

    logger.debug("Registration request successfully validated")

    
    register_request = utils_http.build_request(
        register_url,
        method=method,
        payload_dict=register_payload.to_dict(),
        headers=register_headers
        )

    logger.info("Sending registration request")


    status, server_response= utils_http.send_http_json_request(register_request)

    logger.debug("Server responded with HTTP %d | Message: %s", status, server_response.get("message", ""))
    
    id = server_response.get("id", None)

    if not isinstance(id, str) or not id.strip():
        raise utils_http.InvalidResponseError(
            "Registration response contains no valid agent ID"
        )

    

    new_agent = agent.Agent(
        agent_config=agent.AgentConfig(
            hostname=hostname,
        ),
        agent_auth=agent.AgentAuth(
            agent_id=id,
            agent_token=token,
            agent_mac=mac,
        ),
        agent_version=AGENT_VERSION
    )

    utils_json.validate_json_to_schema(new_agent.to_dict(), AGENT_JSON_SCHEMA_FILE)

    basic_config.agent = new_agent
    logger.info("Agent successfully registered")

    return True

    
   

    
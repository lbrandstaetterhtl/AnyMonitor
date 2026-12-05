# Utils imports
from . import utils_validate
from . import utils_json


#Python default imports
import urllib.request
import urllib.parse


class InvalidResponseError(Exception):
    pass



HTTP_METHODS = [
    "GET",
    "QUERY",
    "HEAD",
    "POST",
    "PUT",
    "DELETE",
    "CONNECT",
    "OPTIONS",
    "TRACE",
    "PATCH"
]


HTTP_ERROR_MESSAGES = {
    400: "Invalid request",
    401: "Invalid authentication credentials",
    403: "Access denied",
    404: "Requested resource not found",
    408: "Request timeout",
    409: "Resource conflict",
    415: "Invalid Content-Type",
    422: "Invalid request fields",
    429: "Too many requests"
}



def build_url(
    host: str,
    path: str = "",
    port: int | None = None,
    scheme: str = "http",
    query: dict | None = None
) -> str:

    if scheme not in ("http", "https"):
        raise ValueError("Unsupported URL scheme")

    if not host or any(c in host for c in "/?#@"):
        raise ValueError("Invalid host")

    if port is not None:
        if not 1 <= port <= 65535:
            raise ValueError("Invalid port")

    netloc = host

    if port is not None:
        netloc = f"{host}:{port}"

    path = "/" + path.lstrip("/")

    return urllib.parse.urlunparse((
        scheme,
        netloc,
        path,
        "",
        urllib.parse.urlencode(query or {}, doseq=True),
        ""
    ))





def build_request(
        url: str,
        method: str,
        payload_dict: dict | None = None,
        headers: dict | None = None
        ) -> urllib.request.Request:

    
    utils_validate.is_valid_string(url)

    utils_validate.is_valid_string(method)

    method = method.upper()
    if method not in HTTP_METHODS:
        raise ValueError(f"Given method '{method}' is invalid. Supported methods: {', '.join(HTTP_METHODS)}")

    payload_json = None
    if payload_dict is not None:
        payload_json = utils_json.convert_dict_to_json(payload_dict).encode("utf-8")

    if headers is not None:
        utils_validate.is_valid_dictionary(headers)


    request = urllib.request.Request(
        url,
        data=payload_json,
        headers=headers or {},
        method=method
    )

    return request



    

def _validate_request(request: urllib.request.Request):
    if (
        not request
        or not isinstance(request, urllib.request.Request)
    ):
        raise ValueError(f"Given obj {request} is not of type urllib.request.Request")
  




def send_http_json_request(request: urllib.request.Request, timeout: int = 10) -> tuple[int, dict]:

    _validate_request(request)


    with urllib.request.urlopen(request, timeout=timeout) as response:
        data = response.read()
        status_code = response.status

        try:
            json_data = utils_json.convert_json_to_dict(data)
        except (ValueError, TypeError):
            raise InvalidResponseError(
                "Server did not return a valid JSON object"
            ) from None

    
    return (status_code, json_data)

import logging
from enum import Enum

from .utils_file import prepare_file_path

class LogFormats(Enum):
    DATE = "%(asctime)s "
    LEVEL = "%(levelname)s "
    MESSAGE = "%(message)s "
    NAME = "%(name)s "
    FILENAME = "%(filename)s "
    FUNCNAME = "%(funcName)s "


def setup_logging(
        log_file: str, 
        format_list: list[LogFormats], 
        level : int = logging.INFO
        ):
    form = "".join(f.value for f in format_list)

    prepare_file_path(log_file)

    formatter = logging.Formatter(form)

    console_handler = logging.StreamHandler()
    file_handler = logging.FileHandler(
        log_file,
        encoding="utf-8"
    )
    console_handler.setFormatter(formatter)
    file_handler.setFormatter(formatter)

    logging.basicConfig(
            level=level,
            handlers=[
                console_handler,
                file_handler
            ]
        )


    






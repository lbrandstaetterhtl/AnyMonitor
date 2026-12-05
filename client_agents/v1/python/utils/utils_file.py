import os

from . import utils_validate
from enum import IntFlag



class AccesMode(IntFlag):
    WRITE = os.W_OK
    READ = os.R_OK
    EXECUTE = os.X_OK

def does_file_exist(file_path: str ) -> bool:
    utils_validate.is_valid_string(file_path)
    return os.path.isfile(file_path)



    


def prepare_file_path(file_path: str):
    utils_validate.is_valid_string(obj=file_path)


    file_path = os.path.abspath(file_path)

    if os.path.lexists(file_path) and not os.path.isfile(file_path):
        raise ValueError(f"Given path '{file_path}' is not a file")

    
    parent_dir = os.path.dirname(file_path)

    os.makedirs(parent_dir, exist_ok=True)

    return file_path





def write_file_save(
        file_path: str, 
        data,

        ) -> None:

    prepare_file_path(file_path)
    tmp_file: str = file_path + ".tmp"

    with open(tmp_file, "w", encoding="utf-8") as f:
        f.write(data)

    os.replace(tmp_file, file_path)
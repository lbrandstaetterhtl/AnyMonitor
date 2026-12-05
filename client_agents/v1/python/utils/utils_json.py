import json
import os
from jsonschema import validate, FormatChecker

from . import utils_validate
from . import utils_file



JSON_DEFAULT_FACTORIES = {
    "object": dict,
    "array": list,
    "string": str,
    "integer": int,
    "number": float,
    "boolean": bool,
    "null": type(None)
}



def convert_dict_to_json(dictionary: dict) -> str:

    
    utils_validate.is_valid_dictionary(dictionary)
    
    json_data: str = json.dumps(dictionary)
    return json_data




def convert_json_to_dict(json_data: str) -> dict:
    data = json.loads(json_data)

    if not isinstance(data, dict):
        raise TypeError("Expected JSON object")

    return data



def read_json_file(file_path: str) -> dict:
    with open(file_path, "r", encoding="utf-8") as file:
        data = json.load(file)

    if not isinstance(data, dict):
        raise TypeError("Expected JSON object")

    return data




def write_json_file(file_path: str, dictionary: dict) -> None:

    data = json.dumps(dictionary, indent=4)

    utils_file.write_file_save(file_path, data)    

    


def iter_value_from_json(base, key_name: str):
    if isinstance(base, dict):
        for key, value in base.items():
            if key == key_name:
                yield value
                
            yield from iter_value_from_json(value, key_name)

    elif isinstance(base, list):
        for item in base:
            yield from iter_value_from_json(item, key_name)





def validate_json_to_schema(dictionary: dict, schema_file_path):
    utils_validate.is_valid_dictionary(obj=dictionary)

    schema = read_json_file(schema_file_path)
#Returns none if it is okay else raises ValidationError
    validate(instance= dictionary, schema=schema, format_checker=FormatChecker())



    




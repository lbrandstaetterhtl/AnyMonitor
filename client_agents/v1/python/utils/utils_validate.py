
def is_valid_dictionary(obj: dict, return_exception: bool = True) -> bool:

    is_valid: bool = True
    if (
        not obj
        or not isinstance(obj, dict)
    ):
        is_valid = False

    if return_exception and not is_valid:
        raise ValueError(f"Invalid dictionary")

    return is_valid




def is_valid_string(obj : str, return_exception: bool = True) -> bool:
    is_valid: bool = True
    if (
        not obj
        or not isinstance(obj, str)
        or not obj.strip()    
        ):
        is_valid = False

    if return_exception and not is_valid:
        raise ValueError(f"Invalid string")

    return is_valid





def is_valid_int(obj: int, return_exception: bool = True) -> bool:

    is_valid: bool = True

    if (
        not obj
        or not isinstance(obj, int)
    ):
        is_valid = False

    if return_exception and not is_valid:
        raise ValueError("Invalid int")

    return is_valid
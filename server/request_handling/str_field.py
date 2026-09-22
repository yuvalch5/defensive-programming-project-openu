NAME_SIZE = 255
DEFAULT_FIELD_NAME = "String field"

def parse_str_field(field_bytes, field_name=""):
    # when the caller does not say which field is parsed,use the default error message for "String field"
    if not field_name:
        field_name = DEFAULT_FIELD_NAME

    if len(field_bytes) != NAME_SIZE:
        raise ValueError(f"Invalid {field_name} length, expected {NAME_SIZE}, received {len(field_bytes)}")

    for index, byte in enumerate(field_bytes):
        if byte == 0:
            name = field_bytes[:index].decode("ascii")

            if not name:
                raise ValueError(f"{field_name} cannot be empty")

            if not name.isprintable():
                raise ValueError(f"{field_name} must contain printable ASCII characters only")

            return name

    raise ValueError(f"Could not find a null terminator at the {field_name} field")

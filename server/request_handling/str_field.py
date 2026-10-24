STRING_FIELD_SIZE = 255
DEFAULT_FIELD_NAME = "String field"

# a utility function that parses a str field in the server side
# many str fields need to get the same parsing so i extracted it to a separate utility file
def parse_str_field(field_bytes, field_name=""):
    # when the caller does not say which field is parsed, use the default error message for "String field"
    if not field_name:
        field_name = DEFAULT_FIELD_NAME

    if len(field_bytes) != STRING_FIELD_SIZE:
        raise ValueError(f"Invalid {field_name} length, expected {STRING_FIELD_SIZE}, received {len(field_bytes)}")

    # the field is always 255 bytes: the field ends at the first null terminator, and the rest is padding
    for index, byte in enumerate(field_bytes):
        if byte == 0:
            name = field_bytes[:index].decode("ascii")

            # name must not be empty
            if not name:
                raise ValueError(f"{field_name} cannot be empty")

            # name must be printable (should not contain char such as \0, \t, \n)
            if not name.isprintable():
                raise ValueError(f"{field_name} must contain printable ASCII characters only")

            return name

    raise ValueError(f"Could not find a null terminator at the {field_name} field")

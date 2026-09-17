NAME_SIZE = 255

def parse_client_name(name_bytes):
    if len(name_bytes) != NAME_SIZE:
        raise ValueError(f"Invalid client name field length, expected {NAME_SIZE}, received {len(name_bytes)}")

    for index, byte in enumerate(name_bytes):
        if byte == 0:
            name = name_bytes[:index].decode("ascii")

            if not name:
                raise ValueError("Client name cannot be empty")

            if not name.isprintable():
                raise ValueError("Client name must contain printable ASCII characters only")

            return name

    raise ValueError("Could not find a null terminator at the client name field")
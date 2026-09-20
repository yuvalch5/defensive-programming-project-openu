PROTOCOL_VERSION = 3

REQUEST_CODES = {
    "registration": 825,
    "get_public_key_from_client": 826,
    "reconnect": 827,
    "send_file": 828,
}

REQUEST_PAYLOAD_SIZES = {
    REQUEST_CODES["registration"]: 255,
    REQUEST_CODES["get_public_key_from_client"]: 415,
    REQUEST_CODES["reconnect"]: 255,
    REQUEST_CODES["send_file"]: None,
}
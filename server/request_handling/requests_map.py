PROTOCOL_VERSION = 3

REQUEST_CODES = {
    "registration": 825,
    "get_public_key_from_client": 826,
    "reconnect": 827,
    "send_file": 828,
    "crc_valid": 900,
    "crc_invalid_and_resend": 901,
    "crc_invalid_give_up": 902,
}

REQUEST_PAYLOAD_SIZES = {
    REQUEST_CODES["registration"]: 255,
    REQUEST_CODES["get_public_key_from_client"]: 415,
    REQUEST_CODES["reconnect"]: 255,
    REQUEST_CODES["send_file"]: None,
    REQUEST_CODES["crc_valid"]: 255,
    REQUEST_CODES["crc_invalid_and_resend"]: 255,
    REQUEST_CODES["crc_invalid_give_up"]: 255,
}

# invert code number to request name for the crc requests
CRC_REQUEST_NAMES = {
    REQUEST_CODES["crc_valid"]: "crc_valid",
    REQUEST_CODES["crc_invalid_and_resend"]: "crc_invalid_and_resend",
    REQUEST_CODES["crc_invalid_give_up"]: "crc_invalid_give_up",
}
SERVER_VERSION = 3

RESPONSE_CODES = {
    "registration_success": 1600,
    "registration_fail": 1601,
}

RESPONSE_PAYLOAD_SIZES = {
    RESPONSE_CODES["registration_success"]: 16,
    RESPONSE_CODES["registration_fail"]: 0,
}

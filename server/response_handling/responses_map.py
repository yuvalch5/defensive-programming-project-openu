SERVER_VERSION = 3

RESPONSE_CODES = {
    "registration_success": 1600,
    "registration_fail": 1601,
    "send_aes_key_to_client": 1602,
    "general_error": 1607,
}

RESPONSE_PAYLOAD_SIZES = {
    RESPONSE_CODES["registration_success"]: 16,
    RESPONSE_CODES["registration_fail"]: 0,
    RESPONSE_CODES["send_aes_key_to_client"]: None, # the key size is not a constant, will be treated separately later
    RESPONSE_CODES["general_error"]: None,
}

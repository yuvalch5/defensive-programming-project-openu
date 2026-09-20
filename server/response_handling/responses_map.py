SERVER_VERSION = 3

RESPONSE_CODES = {
    "registration_success": 1600,
    "registration_fail": 1601,
    "send_aes_key_to_client": 1602,
    "file_received": 1603,
    "message_received": 1604,
    "reconnect_success": 1605,
    "reconnect_fail": 1606,
    "general_error": 1607,
}

RESPONSE_PAYLOAD_SIZES = {
    RESPONSE_CODES["registration_success"]: 16,
    RESPONSE_CODES["registration_fail"]: 0,
    RESPONSE_CODES["send_aes_key_to_client"]: None, # the key size is not a constant, will be treated separately later
    RESPONSE_CODES["file_received"]: 279,
    RESPONSE_CODES["message_received"]: 16,
    RESPONSE_CODES["reconnect_success"]: None,
    RESPONSE_CODES["reconnect_fail"]: 16,
    RESPONSE_CODES["general_error"]: 0,
}

from .request import Request
from .str_field import parse_str_field


# requests 900, 901 and 902 - the client reports the result of the CRC comparison
class CrcRequest(Request):
    def __init__(self, request_name):
        if request_name not in {"crc_valid", "crc_invalid_and_resend", "crc_invalid_give_up"}:
            raise ValueError("Invalid request type, can only use requests: crc_valid, crc_invalid_and_resend, crc_invalid_give_up")
        super().__init__(request_name)

    def parse_fields(self, payload):
        return parse_str_field(payload, "File name")
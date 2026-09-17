from .request import Request
from .client_name import parse_client_name
from .client_name import NAME_SIZE

PUBLIC_KEY_SIZE = 160

class PublicKeyRequest(Request):
    def __init__(self):
        super().__init__("get_public_key_from_client")

    def parse_fields(self, payload):
        client_name = parse_client_name(payload[:NAME_SIZE]) # Name takes 255 bytes
        public_key = payload[NAME_SIZE : NAME_SIZE + PUBLIC_KEY_SIZE] # everything after the name field - always the 160 public key bytes

        return client_name, public_key
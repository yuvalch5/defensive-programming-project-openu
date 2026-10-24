from .request import Request
from .str_field import parse_str_field
from .str_field import STRING_FIELD_SIZE

PUBLIC_KEY_SIZE = 160

# request 826 - the client sends its name and its public key
class PublicKeyRequest(Request):
    def __init__(self):
        super().__init__("get_public_key_from_client")

    def parse_fields(self, payload):
        client_name = parse_str_field(payload[:STRING_FIELD_SIZE], "Client name") # Name takes 255 bytes
        public_key = payload[STRING_FIELD_SIZE: STRING_FIELD_SIZE + PUBLIC_KEY_SIZE] # everything after the name field - always the 160 public key bytes

        return client_name, public_key
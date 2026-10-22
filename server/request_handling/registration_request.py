from .request import Request
from .str_field import parse_str_field


# request 825 - a new client registers with its name
class RegistrationRequest(Request):
    def __init__(self):
        super().__init__("registration")

    def parse_fields(self, payload):
        return parse_str_field(payload, "Client name")
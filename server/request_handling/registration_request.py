from .request import Request
from .client_name import parse_client_name


class RegistrationRequest(Request):
    def __init__(self):
        super().__init__("registration")

    def parse_fields(self, payload):
        return parse_client_name(payload)
from .request import Request
from .client_name import parse_client_name


class ReconnectRequest(Request):
    def __init__(self):
        super().__init__("reconnect")

    def parse_fields(self, payload):
        return parse_client_name(payload)
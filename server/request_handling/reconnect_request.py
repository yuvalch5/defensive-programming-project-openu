from .request import Request
from .str_field import parse_str_field


class ReconnectRequest(Request):
    def __init__(self):
        super().__init__("reconnect")

    def parse_fields(self, payload):
        return parse_str_field(payload, "Client name")
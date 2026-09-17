from .requests_map import REQUEST_CODES
from .requests_map import REQUEST_PAYLOAD_SIZES

# A parent class for all the different requests handled by the server
class Request:
    def __init__(self, request_name):
        self.request_name = request_name
        self.code = REQUEST_CODES[request_name]
        self.size = REQUEST_PAYLOAD_SIZES[self.code]

    # validates the payload length and handles field parsing according to the specific request
    def parse_payload(self, payload):
        if len(payload) != self.size:
            raise ValueError(f"Invalid {self.request_name} request length, expected {self.size}, received {len(payload)}")

        return self.parse_fields(payload)

    # "Virtual" function, implemented by the specific request class
    def parse_fields(self, payload):
        raise NotImplementedError
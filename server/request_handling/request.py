from .requests_map import REQUEST_CODES
from .requests_map import REQUEST_PAYLOAD_SIZES

# A parent class for all the different requests handled by the server
class Request:
    def __init__(self, request_name, minimum_size=0):
        self.request_name = request_name
        self.code = REQUEST_CODES[request_name]
        self.size = REQUEST_PAYLOAD_SIZES[self.code]
        self.minimum_size = minimum_size # relevant for requests with a non fixed payload size

    # validates the payload length and handles field parsing according to the specific request
    def parse_payload(self, payload):
        if self.size is None:
            # requests with a dynamic payload only know their minimum size, the rest is content
            if len(payload) < self.minimum_size:
                raise ValueError(
                    f"Invalid {self.request_name} request length, expected at least {self.minimum_size}, received {len(payload)}")
        elif len(payload) != self.size:
            raise ValueError(
                f"Invalid {self.request_name} request length, expected {self.size}, received {len(payload)}")

        return self.parse_fields(payload)


    # "Virtual" function, implemented by the specific request class
    def parse_fields(self, payload):
        raise NotImplementedError
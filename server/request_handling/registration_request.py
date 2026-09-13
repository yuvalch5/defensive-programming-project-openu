from .requests_map import REQUEST_PAYLOAD_SIZES
from .requests_map import REQUEST_CODES

class RegistrationRequest:
    def __init__(self):
        self.request_name = "registration"
        self.code = REQUEST_CODES[self.request_name]
        self.size = REQUEST_PAYLOAD_SIZES[self.code]

    def parse_name(self, name_bytes):
        name = name_bytes.decode("ascii")

        if not name:
            raise ValueError("Client name cannot be empty")

        if not name.isprintable():
            raise ValueError("Client name must contain printable ASCII characters only")

        return name

    def parse_payload(self, payload):
        if len(payload) != self.size:
            raise ValueError(f"Invalid registration request length, expected {self.size}, received {len(payload)}")
        for index, byte in enumerate(payload):
            if byte == 0:
                name_bytes = payload[:index]
                return self.parse_name(name_bytes)
        raise ValueError(f"Could not find a null terminator at the registration request's payload")
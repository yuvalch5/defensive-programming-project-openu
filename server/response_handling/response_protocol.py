import struct
from .responses_map import SERVER_VERSION, RESPONSE_PAYLOAD_SIZES

RESPONSE_HEADER_SIZE = 7
STRUCT_PACKING_SETTINGS = "<BHI"

class ResponseProtocol:
    def __init__(self, conn):
        self.conn = conn

    def build_header(self, code, payload_size):
        if code not in RESPONSE_PAYLOAD_SIZES:
            raise ValueError(f"Invalid response code {code} is not recognized by the server")

        expected_size = RESPONSE_PAYLOAD_SIZES[code]

        if expected_size is not None and payload_size != expected_size:
            raise ValueError(f"Response code {code} uses invalid size {payload_size}, expected {expected_size}")

        return struct.pack(
            STRUCT_PACKING_SETTINGS,
            SERVER_VERSION,
            code,
            payload_size
        )

    # send the header and the payload
    def send_response(self, code, payload=b""):
        header = self.build_header(code, len(payload))
        self.conn.sendall(header + payload)


import struct

from .responses_map import RESPONSE_PAYLOAD_SIZES, SERVER_VERSION

RESPONSE_HEADER_SIZE = 7
STRUCT_PACKING_SETTINGS = "<BHI"  # 1 byte for the version, 2 bytes for the code and 4 bytes for the payload size

# a class dedicated for building and sending the responses that the server sends to the client
class ResponseProtocol:
    def __init__(self, conn):
        self.conn = conn

    # builds the header of the response
    def build_header(self, code, payload_size):
        # check if the code is a valid code number
        if code not in RESPONSE_PAYLOAD_SIZES:
            raise ValueError(f"Invalid response code {code} is not recognized by the server")

        # validate the size of the payload is that exact expected size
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
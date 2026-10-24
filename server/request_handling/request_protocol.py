import struct

from .request_header import RequestHeader
from .requests_map import PROTOCOL_VERSION, REQUEST_PAYLOAD_SIZES

REQUEST_HEADER_SIZE = 23
STRUCT_HEADER_PARSING_SETTINGS = "<16sBHI"
MAX_PAYLOAD_BYTES = 1024 * 1024 # preventing a disproportional memory allocation from a single request

# a class dedicated for storing, validating and parsing the data received in a request
class RequestProtocol:
    def __init__(self, conn):
        self.conn = conn

    # handle the received header bytes
    def receive_header_bytes_from_conn(self):
        return self.receive_data(REQUEST_HEADER_SIZE)

    def receive_data(self, data_size):
        received_data = bytearray()

        while len(received_data) < data_size:
            # continue adding bytes as long the data does not exceed its dedicated size
            data = self.conn.recv(data_size - len(received_data))

            # socket connection was closed
            if data == b"":
                raise ConnectionError("Connection was unexpectedly closed")
            received_data.extend(data)

        # return data in bytes
        return bytes(received_data)

    # receives the header bytes and parses them according to the protocol in maman06
    def parse_header(self, header_bytes):
        if len(header_bytes) != REQUEST_HEADER_SIZE:
            raise ValueError(f"Invalid header length, expected: {REQUEST_HEADER_SIZE}, received: {len(header_bytes)}")

        # the header is a fixed 23 bytes: 16 for the client id, 1 for the version, 2 for the code and 4 for the payload size
        client_id, version, code, payload_size = struct.unpack(STRUCT_HEADER_PARSING_SETTINGS, header_bytes)

        return RequestHeader(
            client_id,
            version,
            code,
            payload_size
        )

    # validates the fields of a parsed header: the protocol version, that the request code is recognized by the server, and that the payload size is not too large
    def validate_header(self, request_header):
        if request_header.version != PROTOCOL_VERSION:
            raise ValueError(f"Invalid protocol version, expected: {PROTOCOL_VERSION}, received: {request_header.version}")
        if request_header.code not in REQUEST_PAYLOAD_SIZES:
            raise ValueError(f"Invalid request code {request_header.code} is not recognized by the server")
        if request_header.payload_size > MAX_PAYLOAD_BYTES:
            raise ValueError(f"Payload size {request_header.payload_size} exceeds the maximum of {MAX_PAYLOAD_BYTES}")

        expected_size = REQUEST_PAYLOAD_SIZES[request_header.code]

        # a request with a non fixed payload size have a 'None' value in the map, so only fixed size requests are checked here
        if expected_size is not None and request_header.payload_size != expected_size:
            raise ValueError(f"Request code {request_header.code} uses invalid size {request_header.payload_size}, expected {REQUEST_PAYLOAD_SIZES[request_header.code]}")
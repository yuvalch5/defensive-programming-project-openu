from requestHeader import RequestHeader
import struct

REQUEST_HEADER_SIZE = 23

class RequestProtocol:
    def __init__(self, conn):
        self.conn = conn

    def receive_header_bytes_from_conn(self):
        header_from_request = bytearray()

        while len(header_from_request) < REQUEST_HEADER_SIZE:
            # continue adding bytes as long the header isn't 23 bytes long
            data = self.conn.recv(REQUEST_HEADER_SIZE - len(header_from_request))

            # socket connection was closed
            if data == b"":
                raise ConnectionError("Connection was unexpectedly closed")
            header_from_request.extend(data)

        # return header in bytes
        return bytes(header_from_request)

    # receives the header bytes and parses them according to the protocol in maman06
    def parse_header(self, header_bytes):
        if len(header_bytes) != REQUEST_HEADER_SIZE:
            raise ValueError(f"Invalid header length, expected: {REQUEST_HEADER_SIZE}, received: {len(header_bytes)}")

        client_id, version, code, payload_size = struct.unpack("<16sBHI", header_bytes)

        return RequestHeader(
            client_id,
            version,
            code,
            payload_size
        )
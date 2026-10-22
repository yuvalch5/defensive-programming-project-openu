import struct

from .request import Request
from .str_field import parse_str_field

STRUCT_FIXED_FIELDS_PARSING_SETTINGS = "<IIHH255s" # parsing format for struct: I - 4 bytes, H - 2 bytes, 255s - 255 raw bytes
CONTENT_SIZE_BYTES = 4 # I
ORIGINAL_SIZE_BYTES = 4 # I
PACKET_NUMBER_BYTES = 2 # H
TOTAL_PACKETS_BYTES = 2 # H
FILE_NAME_BYTES = 255 # 255s

FIXED_FIELDS_BYTES = CONTENT_SIZE_BYTES + ORIGINAL_SIZE_BYTES + PACKET_NUMBER_BYTES + TOTAL_PACKETS_BYTES + FILE_NAME_BYTES

# request 828 - a single packet of a file sent by the client
class SendFileRequest(Request):
    def __init__(self):
        super().__init__("send_file", FIXED_FIELDS_BYTES)

    def parse_fields(self, payload):
        content_size, original_size, packet_number, total_packets, file_name_bytes = struct.unpack(STRUCT_FIXED_FIELDS_PARSING_SETTINGS, payload[:FIXED_FIELDS_BYTES]) # unpack the fixed fields from the request

        file_name = parse_str_field(file_name_bytes, "File name")
        packet_content = payload[FIXED_FIELDS_BYTES:]  # everything after the fixed fields - the current packet's content

        return content_size, original_size, packet_number, total_packets, file_name, packet_content
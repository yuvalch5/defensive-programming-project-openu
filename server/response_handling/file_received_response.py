import struct

from .pack_fields import pack_name_field
from .response import Response

STRUCT_PACKING_SETTINGS = "<I"


# response 1603 - the file was received and this is the CRC the server calculated for it
class FileReceivedResponse(Response):
    def __init__(self, client_id, content_size, file_name, crc):
        super().__init__("file_received")
        self.client_id = client_id
        self.content_size = content_size
        self.file_name = file_name
        self.crc = crc

    def pack_fields(self):
        client_id_field = self.client_id
        content_size_field = struct.pack(STRUCT_PACKING_SETTINGS, self.content_size)
        file_name_field = pack_name_field(self.file_name)
        crc_field = struct.pack(STRUCT_PACKING_SETTINGS, self.crc)

        # the fields are concatenated in the order the protocol provided in maman06: client id, content size, file name and crc
        return client_id_field + content_size_field + file_name_field + crc_field
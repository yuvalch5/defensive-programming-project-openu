from .responses_map import RESPONSE_CODES, RESPONSE_PAYLOAD_SIZES


# A parent class for all the different responses sent by the server
class Response:
    def __init__(self, response_name):
        self.response_name = response_name
        self.code = RESPONSE_CODES[response_name]
        self.size = RESPONSE_PAYLOAD_SIZES[self.code]

    # validates the payload length and handles field packing according to the specific response
    def pack_payload(self):
        payload = self.pack_fields()

        if self.size is not None and len(payload) != self.size:
            raise ValueError(f"Invalid {self.response_name} response length, expected {self.size}, received {len(payload)}")

        return payload

    # "Virtual" function, implemented by the specific response class
    def pack_fields(self):
        raise NotImplementedError
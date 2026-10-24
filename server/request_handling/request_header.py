# a class dedicated for representing a header of a request received from the client
class RequestHeader:
    def __init__(
        self,
        client_id,
        version,
        code,
        payload_size
    ):
        self.client_id = client_id
        self.version = version
        self.code = code
        self.payload_size = payload_size
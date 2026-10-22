from .response import Response

class ReconnectFailResponse(Response):
    def __init__(self, client_id):
        super().__init__("reconnect_fail")
        self.client_id = client_id

    def pack_fields(self):
        return self.client_id
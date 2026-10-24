from .response import Response


# response 1606 - the reconnection was refused, the client has to register again
class ReconnectFailResponse(Response):
    def __init__(self, client_id):
        super().__init__("reconnect_fail")
        self.client_id = client_id

    def pack_fields(self):
        return self.client_id
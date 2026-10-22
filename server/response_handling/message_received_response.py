from .response import Response

class MessageReceivedResponse(Response):
    def __init__(self, client_id):
        super().__init__("message_received")
        self.client_id = client_id

    def pack_fields(self):
        return self.client_id
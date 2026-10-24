from .response import Response


# response 1604 - confirms receiving request 900 or 902 from the client
class MessageReceivedResponse(Response):
    def __init__(self, client_id):
        super().__init__("message_received")
        self.client_id = client_id

    def pack_fields(self):
        return self.client_id
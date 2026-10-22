from .response import Response


# response 1600 - registration succeeded, this is the new client id
class RegistrationSuccessResponse(Response):
    def __init__(self, client_id):
        super().__init__("registration_success")
        self.client_id = client_id

    def pack_fields(self):
        return self.client_id
from .response import Response


class RegistrationSuccessResponse(Response):
    def __init__(self, client_id):
        super().__init__("registration_success")
        self.client_id = client_id

    def pack_fields(self):
        return self.client_id
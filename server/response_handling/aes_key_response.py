from .response import Response


# responses 1602 and 1605 - the client id and an encrypted AES key
class AesKeyResponse(Response):
    def __init__(self, response_name, client_id, encrypted_aes_key):
        super().__init__(response_name)
        self.client_id = client_id
        self.encrypted_aes_key = encrypted_aes_key

    def pack_fields(self):
        return self.client_id + self.encrypted_aes_key
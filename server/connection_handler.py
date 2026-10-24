from crypto.create_aes_key import create_aes_key
from crypto.rsa_encryption import RSAEncryption
from file_handling.file_from_client import FileFromClient
from request_handling.crc_request import CrcRequest
from request_handling.public_key_request import PublicKeyRequest
from request_handling.reconnect_request import ReconnectRequest
from request_handling.registration_request import RegistrationRequest
from request_handling.request_protocol import RequestProtocol
from request_handling.requests_map import CRC_REQUEST_NAMES, REQUEST_CODES
from request_handling.send_file_request import SendFileRequest
from response_handling.aes_key_response import AesKeyResponse
from response_handling.file_received_response import FileReceivedResponse
from response_handling.message_received_response import MessageReceivedResponse
from response_handling.reconnect_fail_response import ReconnectFailResponse
from response_handling.registration_success_response import RegistrationSuccessResponse
from response_handling.response_protocol import ResponseProtocol
from response_handling.responses_map import RESPONSE_CODES


# class dedicated for handling a single client connection, each connected client gets its own instance so the connection state is not shared between threads
class ConnectionHandler:
    def __init__(self, server, conn):
        self.server = server
        self.request_protocol = RequestProtocol(conn)
        self.response_protocol = ResponseProtocol(conn)
        self.current_client = None # current client which is handled by the server
        self.file_from_client = None # the file currently being received by the server

    # handles registration request 825, sends 1600 if registration succeeded or 1601 if it failed
    def handle_registration(self, payload):
        try:
            registration_request = RegistrationRequest()
            client_name = registration_request.parse_payload(payload)
            client_id = self.server.register_client(client_name)
            self.current_client = self.server.clients[client_name]

        except ValueError as error:
            print(f"Registration failed: {error}")
            self.response_protocol.send_response(RESPONSE_CODES["registration_fail"]) # decided not to implement a class for this because the payload is empty
            return

        response = RegistrationSuccessResponse(client_id)
        self.response_protocol.send_response(response.code, response.pack_payload())
        print(f"Registered client {client_name}: {client_id.hex()}")

    # handles request 826, gets the client's public key and sends back the encrypted aes key in response 1602
    def handle_public_key(self, header, payload):
        try:
            public_key_request = PublicKeyRequest()
            client_name, public_key = public_key_request.parse_payload(payload)

            # response 1602 - got the public key from the client, sending an encrypted aes key
            if client_name not in self.server.clients:
                raise ValueError(f"Client {client_name} not registered")

            client = self.server.clients[client_name]
            self.current_client = client

            if header.client_id != client["id"]:
                raise ValueError(f"Client id in the header of the request does not match the client id of client {client_name}")

            # save the public key for the client
            client["public_key"] = public_key
            # create a new aes key and save it for this client
            aes_key = create_aes_key()
            client["aes_key"] = aes_key
            print(f"AES key for {client_name} has been created successfully")
            # encrypt the aes key with the public key received from the client
            encrypted_aes_key = RSAEncryption(public_key).rsa_encrypt(aes_key)
            # send the client id and the encrypted aes key in response 1602
            response = AesKeyResponse("send_aes_key_to_client", client["id"], encrypted_aes_key)
            self.response_protocol.send_response(response.code, response.pack_payload())


        except ValueError as error:
            print(f"Invalid public key request: {error}")
            self.response_protocol.send_response(RESPONSE_CODES["general_error"]) # decided not to implement a class for this because the payload is empty
            return

        print(f"Received a public key from {client_name}, public key has {len(public_key)} bytes")

    # handles reconnect request 827, sends 1605 if it succeeded or 1606 if the client needs to register again
    def handle_reconnect(self, header, payload):
        try:
            reconnect_request = ReconnectRequest()
            client_name = reconnect_request.parse_payload(payload)

            if client_name not in self.server.clients:
                raise ValueError(f"Non existing client {client_name} cannot reconnect")

            client = self.server.clients[client_name]
            self.current_client = client

            if header.client_id != client["id"]:
                raise ValueError(
                    f"Client id in the header of the request does not match the client id of client {client_name}")

            if client["public_key"] is None:
                raise ValueError(f"Client {client_name} has no public key stored")

            # an existing client gets a new aes key which is encrypted with the public key that is already stored for them
            # replace the previous aes key with a new one for this connection
            aes_key = create_aes_key()
            client["aes_key"] = aes_key
            # encrypt the new aes key with the client's public key saved earlier
            encrypted_aes_key = RSAEncryption(client["public_key"]).rsa_encrypt(aes_key)
            response = AesKeyResponse("reconnect_success", client["id"], encrypted_aes_key)
            self.response_protocol.send_response(response.code, response.pack_payload()) # send the client id and the encrypted AES key in response 1605

        except ValueError as error:
            print(f"Reconnect failed: {error}")
            response = ReconnectFailResponse(header.client_id)
            self.response_protocol.send_response(response.code, response.pack_payload())
            return

        print(f"Client {client_name} reconnected, a new AES key has been created")

    # handles request 828 for a single file packet, sends response 1603 after receiving all packets
    def handle_send_file(self, header, payload):
        try:
            send_file_request = SendFileRequest()
            content_size, original_size, packet_number, total_packets, file_name, packet_content = send_file_request.parse_payload(payload)

            if self.current_client is None:
                raise ValueError("A file cannot be sent without a valid client")

            if header.client_id != self.current_client["id"]:
                raise ValueError(f"The client id in the request header does not match the client id of client {self.current_client['name']}")

            if self.current_client["aes_key"] is None:
                raise ValueError("A file cannot be sent without an AES key")

            # the first packet opens a new file, the rest are appended to the one already open
            if self.file_from_client is None:
                self.file_from_client = FileFromClient(self.current_client["name"], file_name, self.current_client["aes_key"], original_size, total_packets)

            self.file_from_client.write_packet(packet_number, packet_content)

            if self.file_from_client.is_finished_receiving_file():
                self.file_from_client.finish_receiving_file()
                print(f"Received file '{file_name}' from client '{self.current_client['name']}', file size: {original_size} bytes")
                print(f"Saved to '{self.file_from_client.file_path}'")

                # the same file can be sent by the same client more than once, for example in reconnection attempts or after crc failures,
                # so the record is searched first instead of appending a new one every time
                received_file = None
                for current_file in self.server.received_files:
                    if current_file["client_id"] == self.current_client["id"] and current_file["file_name"] == file_name:
                        received_file = current_file
                        break

                # the current file has no record yet
                if received_file is None:
                    received_file = {
                        "client_id": self.current_client["id"],
                        "client_name": self.current_client["name"],
                        "file_name": file_name,
                        "path_name": self.file_from_client.file_path,
                    }
                    self.server.received_files.append(received_file)

                received_file["verified"] = False # the verification always applies to the current run only

                # response 1603 handling
                response = FileReceivedResponse(self.current_client["id"], content_size, file_name, self.file_from_client.calculate_file_crc())
                self.response_protocol.send_response(response.code, response.pack_payload())

                self.file_from_client = None # reset for the next file from this client

        except (ValueError, OSError) as error:
            if self.file_from_client is not None:
                self.file_from_client.abort_receiving_file()  # close the file and delete to prevent storing a partial after a failure
                self.file_from_client = None # reset for next client / next new receive file request

            print(f"Receiving a file failed: {error}")
            self.response_protocol.send_response(RESPONSE_CODES["general_error"])
            return

    # handles crc requests 900, 901 and 902, sends 1604 for 900 and 902, or waits for the file again after 901
    def handle_crc_result(self, header, payload):
        try:
            crc_request = CrcRequest(CRC_REQUEST_NAMES[header.code])
            file_name = crc_request.parse_payload(payload)

            if self.current_client is None:
                raise ValueError("A CRC result cannot be sent without a valid client")

            if header.client_id != self.current_client["id"]:
                raise ValueError(f"The client id in the request header does not match the client id of client {self.current_client['name']}")

            # the client confirmed the crc, mark the file it sent as verified
            if CRC_REQUEST_NAMES[header.code] == "crc_valid":
                for received_file in self.server.received_files:
                    if received_file["client_id"] == self.current_client["id"] and received_file["file_name"] == file_name:
                        received_file["verified"] = True

            # response 1604 is sent only for requests 900 and 902
            if CRC_REQUEST_NAMES[header.code] != "crc_invalid_and_resend":
                response = MessageReceivedResponse(self.current_client["id"])
                self.response_protocol.send_response(response.code, response.pack_payload())

        except ValueError as error:
            print(f"Handling a CRC result failed: {error}")
            self.response_protocol.send_response(RESPONSE_CODES["general_error"])
            return

        print(f"Client '{self.current_client['name']}' sent CRC result '{crc_request.request_name}' for file '{file_name}'")

    # reads requests from the client in a loop and calls the matching function according to the request code
    def handle_connection(self):
        while True:
            try:
                header_bytes = self.request_protocol.receive_header_bytes_from_conn()
                header = self.request_protocol.parse_header(header_bytes)
                self.request_protocol.validate_header(header)
                payload = self.request_protocol.receive_data(header.payload_size)

            except ValueError as error:
                print(f"Invalid request: {error}")
                self.response_protocol.send_response(RESPONSE_CODES["general_error"])
                return

            # Registration request handling
            if header.code == REQUEST_CODES["registration"]:
                self.handle_registration(payload)

            # Public key from client request handling
            elif header.code == REQUEST_CODES["get_public_key_from_client"]:
                self.handle_public_key(header, payload)

            # Reconnect request handling
            elif header.code == REQUEST_CODES["reconnect"]:
                self.handle_reconnect(header, payload)

            # File from client request handling
            elif header.code == REQUEST_CODES["send_file"]:
                self.handle_send_file(header, payload)

            # CRC result request handling
            elif header.code in CRC_REQUEST_NAMES:
                self.handle_crc_result(header, payload)


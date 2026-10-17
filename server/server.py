from pathlib import Path

from crypto.create_aes_key import create_aes_key
from crypto.rsa_encryption import RSAEncryption
from file_handling.file_from_client import FileFromClient
from request_handling.crc_request import CrcRequest
from request_handling.public_key_request import PublicKeyRequest
from request_handling.reconnect_request import ReconnectRequest
from request_handling.registration_request import RegistrationRequest
from request_handling.request_protocol import RequestProtocol
from request_handling.requests_map import REQUEST_CODES, CRC_REQUEST_NAMES
from request_handling.send_file_request import SendFileRequest
from response_handling.pack_fields import pack_name_field
from response_handling.response_protocol import ResponseProtocol
import socket
import uuid
import struct
import threading

from response_handling.responses_map import RESPONSE_CODES

DEFAULT_PORT = 1369
MAX_LINE_LENGTH = 64
MAX_PORT_VALUE = 65535
MIN_PORT_VALUE = 1
HOST = "127.0.0.1"
MAX_DATA_SIZE = 1024
CLIENT_TIMEOUT_SECONDS = 300

class Server:
    def __init__(self):
        try:
            self.port = self.read_port()
        except FileNotFoundError:
            print(f"Warning: port.info was not found, " f"using port {DEFAULT_PORT}")
            self.port = DEFAULT_PORT
        self.clients_lock = threading.Lock()
        self.clients = {}

    def read_port(self):
        port_path = Path(__file__).resolve().parent / "port.info"

        with open(port_path, "r", encoding="ascii") as file:
            line = file.readline(MAX_LINE_LENGTH)

            if line == "":
                raise ValueError("File \'port.info\' is empty")

            if len(line) >= MAX_LINE_LENGTH:
                raise ValueError("Line is too long")

            if file.readline(1) != "":
                raise ValueError("File \'port.info\' must contain 1 line only dedicated for the port")

            port_text = line.strip()

            if not port_text or not port_text.isascii() or not port_text.isdecimal():
                raise ValueError("Port must consist of ASCII digits only")

            port = int(port_text)

            if not MIN_PORT_VALUE <= port <= MAX_PORT_VALUE:
                raise ValueError(f"Port must be between {MIN_PORT_VALUE} and {MAX_PORT_VALUE}")

            return port

    def register_client(self, client_name):
        with self.clients_lock:
            if client_name in self.clients:
                raise ValueError(f"Client {client_name} already registered")
            client_uuid = uuid.uuid4().bytes
            self.clients[client_name] = {
                "id": client_uuid,
                "name": client_name,
                "public_key": None,
                "aes_key": None,
            }
            return client_uuid

    def handle_connection(self, conn):
        request_protocol = RequestProtocol(conn)
        response_protocol = ResponseProtocol(conn)
        current_client = None # current client which is handled by the server
        file_from_client = None # the file currently being received by the server

        while True:
            try:
                header_bytes = request_protocol.receive_header_bytes_from_conn()
                header = request_protocol.parse_header(header_bytes)
                request_protocol.validate_header(header)
                payload = request_protocol.receive_data(header.payload_size)

            except ValueError as error:
                print(f"Invalid request: {error}")
                response_protocol.send_response(RESPONSE_CODES["registration_fail"])
                return

            # Registration request handling
            if header.code == REQUEST_CODES["registration"]:
                try:
                    registration_request = RegistrationRequest()
                    client_name = registration_request.parse_payload(payload)
                    client_id = self.register_client(client_name)
                    current_client = self.clients[client_name]

                except ValueError as error:
                    print(f"Registration failed: {error}")
                    response_protocol.send_response(RESPONSE_CODES["registration_fail"])
                    continue

                response_protocol.send_response(RESPONSE_CODES["registration_success"], client_id)
                print(f"Registered client {client_name}: {client_id.hex()}")

            # Public key from client request handling
            elif header.code == REQUEST_CODES["get_public_key_from_client"]:
                try:
                    public_key_request = PublicKeyRequest()
                    client_name, public_key = public_key_request.parse_payload(payload)

                    # response 1602 - got the public key from the client, sending an encrypted AES key
                    if client_name not in self.clients:
                        raise ValueError(f"Client {client_name} not registered")

                    client = self.clients[client_name]
                    current_client = client

                    if header.client_id != client["id"]:
                        raise ValueError(f"Client id in the header of the request does not match the client id of client {client_name}")

                    # save the public key for the client
                    client["public_key"] = public_key
                    aes_key = create_aes_key()
                    client["aes_key"] = aes_key
                    print(f"AES key for {client_name}: {aes_key.hex()}")
                    encrypted_aes_key = RSAEncryption(public_key).rsa_encrypt(aes_key)
                    response_protocol.send_response(RESPONSE_CODES["send_aes_key_to_client"], client["id"] + encrypted_aes_key)


                except ValueError as error:
                    print(f"Invalid public key request: {error}")
                    response_protocol.send_response(RESPONSE_CODES["general_error"])
                    continue

                print(f"Received a public key from {client_name}, public key has {len(public_key)} bytes")

            # Reconnect request handling
            elif header.code == REQUEST_CODES["reconnect"]:
                try:
                    reconnect_request = ReconnectRequest()
                    client_name = reconnect_request.parse_payload(payload)

                    if client_name not in self.clients:
                        raise ValueError(f"Non existing client {client_name} cannot reconnect")

                    client = self.clients[client_name]
                    current_client = client

                    if header.client_id != client["id"]:
                        raise ValueError(f"Client id in the header of the request does not match the client id of client {client_name}")

                    if client["public_key"] is None:
                        raise ValueError(f"Client {client_name} has no public key stored")

                    # an existing client gets a new aes key which is encrypted with the public key that is already stored for them
                    aes_key = create_aes_key()
                    client["aes_key"] = aes_key
                    encrypted_aes_key = RSAEncryption(client["public_key"]).rsa_encrypt(aes_key)
                    response_protocol.send_response(RESPONSE_CODES["reconnect_success"], client["id"] + encrypted_aes_key)

                except ValueError as error:
                    print(f"Reconnect failed: {error}")
                    response_protocol.send_response(RESPONSE_CODES["reconnect_fail"], header.client_id)
                    continue

                print(f"Client {client_name} reconnected, new AES key: {aes_key.hex()}")

            # File from client request handling
            elif header.code == REQUEST_CODES["send_file"]:
                try:
                    send_file_request = SendFileRequest()
                    content_size, original_size, packet_number, total_packets, file_name, packet_content = send_file_request.parse_payload(payload)

                    if current_client is None:
                        raise ValueError("A file cannot be sent without a valid client")

                    if header.client_id != current_client["id"]:
                        raise ValueError(f"The client id in the request header does not match the client id of client {current_client['name']}")

                    if current_client["aes_key"] is None:
                        raise ValueError("A file cannot be sent without an AES key")

                    # the first packet opens a new file, the rest are appended to the one already open
                    if file_from_client is None:
                        file_from_client = FileFromClient(current_client["name"], file_name, current_client["aes_key"], original_size, total_packets)

                    file_from_client.write_packet(packet_number, packet_content)

                    if file_from_client.is_finished_receiving_file():
                        file_from_client.finish_receiving_file()
                        print(f"Received file '{file_name}' from client '{current_client['name']}', file size: {original_size} bytes")

                        # response 1603 handling
                        client_id_field = current_client["id"]
                        content_size_field = struct.pack("<I", content_size)
                        file_name_field = pack_name_field(file_name)
                        crc_field = struct.pack("<I", file_from_client.calculate_file_crc()) # < - little-endian, I - unsigned int of size of 32 bytes

                        payload_to_send = client_id_field + content_size_field + file_name_field + crc_field
                        response_protocol.send_response(RESPONSE_CODES["file_received"], payload_to_send)


                        file_from_client = None # reset for next client / next new receive file request

                except ValueError as error:
                    if file_from_client is not None:
                        file_from_client.abort_receiving_file() # close the file and delete
                        file_from_client = None

                    print(f"Receiving a file failed: {error}")
                    response_protocol.send_response(RESPONSE_CODES["general_error"])
                    continue

            # CRC result request handling
            elif header.code in CRC_REQUEST_NAMES:
                try:
                    crc_request = CrcRequest(CRC_REQUEST_NAMES[header.code])
                    file_name = crc_request.parse_payload(payload)

                    if current_client is None:
                        raise ValueError("A CRC result cannot be sent without a valid client")

                    if header.client_id != current_client["id"]:
                        raise ValueError(f"The client id in the request header does not match the client id of client {current_client['name']}")

                    # response 1604 is sent only for requests 900 and 902
                    if CRC_REQUEST_NAMES[header.code] != "crc_invalid_and_resend":
                        response_protocol.send_response(RESPONSE_CODES["message_received"], current_client["id"])

                except ValueError as error:
                    print(f"Handling a CRC result failed: {error}")
                    response_protocol.send_response(RESPONSE_CODES["general_error"])
                    continue

                print(f"Client '{current_client['name']}' sent CRC result '{crc_request.request_name}' for file '{file_name}'")



    def server_listen(self):
        with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
            s.bind((HOST, self.port))
            s.listen() # set the server for listening to new connections
            print(f"Server is listening on {HOST}:{self.port}")

            while True:
                conn, addr = s.accept() # get address of connecting client and a socket for the connection

                # set a client connection as a daemon to prevent idle clients from holding the server open
                client_thread = threading.Thread(target=self.handle_client_connection, args=(conn, addr), daemon=True)
                client_thread.start()


    # A single connected client which is always running inside of a thread to allow multiple clients to connect to the server in the same time
    def handle_client_connection(self, conn, addr):
        with conn:
            conn.settimeout(CLIENT_TIMEOUT_SECONDS) # a client is automatically disconnected from the server after 5 minutes of no activity on the socket
            print("Connected by", addr) # who connected to the server

            try:
                self.handle_connection(conn)
            except OSError as error:
                print(f"Connection with {addr} failed: {error}")
from pathlib import Path

from connection_handler import ConnectionHandler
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
                ConnectionHandler(self, conn).handle_connection()
            except OSError as error:
                print(f"Connection with {addr} failed: {error}")
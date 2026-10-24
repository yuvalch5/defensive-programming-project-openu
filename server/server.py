import socket
import threading
import uuid
from pathlib import Path

from connection_handler import ConnectionHandler

DEFAULT_PORT = 1369
MAX_LINE_LENGTH = 64
MAX_PORT_VALUE = 65535
MIN_PORT_VALUE = 1
HOST = "127.0.0.1"
MAX_DATA_SIZE = 1024
CLIENT_TIMEOUT_SECONDS = 300

# represents the server in the app, its actions with multiple clients and setting it up for new connections and requests
class Server:
    def __init__(self):
        try:
            self.port = self.read_port()
        except FileNotFoundError:
            print(f"Warning: port.info was not found, " f"using port {DEFAULT_PORT}")
            self.port = DEFAULT_PORT
        self.clients_lock = threading.Lock()
        self.clients = {}
        self.received_files = []

    # extracts the port number from the port.info file
    def read_port(self):
        port_path = Path(__file__).resolve().parent / "port.info"

        with open(port_path, "r", encoding="ascii") as file:
            line = file.readline(MAX_LINE_LENGTH)

            # empty file - no port to read in port.info
            if line == "":
                raise ValueError("File \'port.info\' is empty")

            # preventing a potentially extremely long line (a line could be as long as the client chooses if the server does not check this)
            if len(line) >= MAX_LINE_LENGTH:
                raise ValueError("Line is too long")

            # the file must contain one single line with the port number, nothing less and nothing more
            if file.readline(1) != "":
                raise ValueError("File \'port.info\' must contain 1 line only dedicated for the port")

            port_text = line.strip() # remove white spaces from the port's line (before the port and after the port)

            # check that the port consists only of numbers
            if not port_text or not port_text.isascii() or not port_text.isdecimal():
                raise ValueError("Port must consist of ASCII digits only")

            port = int(port_text)

            if not MIN_PORT_VALUE <= port <= MAX_PORT_VALUE:
                raise ValueError(f"Port must be between {MIN_PORT_VALUE} and {MAX_PORT_VALUE}")

            return port

    # registers a new client by adding a new entry to the clients dict
    def register_client(self, client_name):
        # for working with multiple clients, each registration is a critical segment and is protected with a lock
        # the check and the insert must happen together, otherwise two threads with the same name could both pass the check
        with self.clients_lock:
            if client_name in self.clients:
                raise ValueError(f"Client {client_name} already registered")
            client_uuid = uuid.uuid4().bytes # 16 bytes for the client id
            self.clients[client_name] = {
                "id": client_uuid,
                "name": client_name,
                "public_key": None, # filled later by request 826
                "aes_key": None, # a new aes key is generated on every key exchange and every reconnection of an existing client
            }
            return client_uuid


    # listens for connection requests from clients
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
                # the actual connection handling of the client - most of the logic for handling a client in the server is handled by this object
                ConnectionHandler(self, conn).handle_connection()
            except OSError as error:
                print(f"Connection with {addr} failed: {error}")
from pathlib import Path
from request_handling.registration_request import RegistrationRequest
from request_handling.request_protocol import RequestProtocol
import socket

DEFAULT_PORT = 1369
MAX_LINE_LENGTH = 64
MAX_PORT_VALUE = 65535
MIN_PORT_VALUE = 1
HOST = "127.0.0.1"
MAX_DATA_SIZE = 1024

class Server:
    def __init__(self):
        try:
            self.port = self.read_port()
        except FileNotFoundError:
            print(f"Warning: port.info was not found, " f"using port {DEFAULT_PORT}")
            self.port = DEFAULT_PORT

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

    # code from pages 116-117 in the studying guide
    def server_listen(self):
        with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
            s.bind((HOST, self.port))
            s.listen() # set the server for listening for new connections
            conn, addr = s.accept() # get address of connecting client and a socket for the connection

            with conn:
                print('Connected by', addr) # who connected to the server
                request_protocol = RequestProtocol(conn)
                header_bytes = request_protocol.receive_header_bytes_from_conn()
                header = request_protocol.parse_header(header_bytes)

                try:
                    request_protocol.validate_header(header)
                    payload = request_protocol.receive_data(header.payload_size)
                    registration_request = RegistrationRequest()
                    parsed_payload = registration_request.parse_payload(payload)

                except ValueError as error:
                    print(f"Invalid request: {error}")
                    return

                print(f"client ID: {header.client_id.hex()}, version: {header.version}, code: {header.code}, payload size: {header.payload_size}, parsed payload: {parsed_payload}")
                # while True:
                #     data = conn.recv(MAX_DATA_SIZE)
                #     text = data.decode("utf-8")
                #     print("Received message: " + text)
                #     print("Enter message ")
                #     reply = input() # prompt the server to respond
                #     replydata = bytearray(reply, "utf-8")
                #     newdata = bytearray(MAX_DATA_SIZE)
                #     for i in range(min(len(replydata), len(newdata))):
                #         newdata[i] = replydata[i]
                #     conn.sendall(newdata)



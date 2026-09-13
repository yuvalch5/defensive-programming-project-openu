from pathlib import Path

MAX_LINE_LENGTH = 64
MAX_PORT_VALUE = 65535
MIN_PORT_VALUE = 1

def read_port():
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
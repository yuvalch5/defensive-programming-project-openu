from port_reader import read_port
DEFAULT_PORT = 1369

def main():
    try:
        port = read_port()
    except FileNotFoundError:
        print(f"Warning: port.info was not found, using port {DEFAULT_PORT}")
        port = DEFAULT_PORT
    except ValueError as error:
        print(f"Invalid port configuration: {error}")
        return
    except OSError as error:
        print(f"Cannot read file \'port.info\': {error}")
        return
    else:
        print("Port configuration loaded successfully")

    print (f"Using port {port}")



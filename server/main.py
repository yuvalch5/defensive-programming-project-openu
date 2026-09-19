from server import Server

def main():
    # set new server and init a port
    try:
        server = Server()
    except ValueError as error:
        print(f"Invalid port configuration: {error}")
        return
    except OSError as error:
        print(f"Cannot read file 'port.info': {error}")
        return

    print(f"Server initialized successfully. Using port {server.port}")

    # set server to start listening to new connections
    try:
        server.server_listen()
    except OSError as error:
        print(f"Network error: {error}")
        return

if __name__ == "__main__":
    main()
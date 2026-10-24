from server import Server


# the main function of the server
def main():
    # set new server and init a port
    try:
        server = Server() # initiates a new server object
    except ValueError as error:
        print(f"Invalid port configuration: {error}")
        return
    except OSError as error:
        print(f"Cannot read file 'port.info': {error}")
        return

    print(f"Server initialized successfully. Using port {server.port}")

    # set server to start listening to new connections
    try:
        server.server_listen() # listen to connection requests from clients
    except OSError as error:
        print(f"Network error: {error}")
        return

# running the main function only when this file is the one being executed, and not when it is imported as a module
if __name__ == "__main__":
    main()
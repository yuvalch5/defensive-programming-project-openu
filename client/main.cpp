#include <iostream>
#include "Client.h"
#include "file-management/MeInfo.h"

// The main program of the client
int main() {
    try {
        Client client("transfer.json");
        // a client registers only once - if me.info exists it is already known to the server
        // if the server refuses the reconnection attempt, the client registers again as a new client
        if (!MeInfo(MeInfo::ME_INFO_PATH).does_file_exist() || !client.reconnect()) {
            client.register_client();
            client.exchange_keys();
        }
        // the client sends all of the files listed in the transfer.json file one after the other
        for (const std::string& file_path : client.get_file_paths()) {
            client.send_file(file_path);
        }
    }
    catch (const std::exception& error) {
        std::cerr << "Exception: " << error.what() << std::endl;
        return 1;
    }

    return 0;
}
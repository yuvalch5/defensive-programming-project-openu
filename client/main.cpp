#include <iostream>
#include "Client.h"
#include "file-management/MeInfo.h"

int main() {
    try {
        Client client("transfer.json");
        // a client registers only once - if me.info exists it is already known to the server
        if (MeInfo(MeInfo::ME_INFO_PATH).does_file_exist()) {
            client.reconnect();
        }
        else {
            client.register_client();
            client.exchange_keys();
        }

        client.send_file();
    }
    catch (const std::exception& error) {
        std::cerr << "Exception: " << error.what() << std::endl;
        return 1;
    }

    return 0;
}
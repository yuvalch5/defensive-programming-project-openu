#include <iostream>
#include "Client.h"
#include "me-info/MeInfo.h"

int main() {
    try {
        // a client registers only once - if me.info exists it is already known to the server
        if (MeInfo::does_me_info_exist(MeInfo::ME_INFO_PATH)) {
            std::cout << "Client is already registered, reconnect request is not implemented yet" << std::endl;
            return 0;
        }

        Client client("transfer.json");
        client.register_client();
        client.exchange_keys();
    }
    catch (const std::exception& error) {
        std::cerr << "Exception: " << error.what() << std::endl;
        return 1;
    }

    return 0;
}
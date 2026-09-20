#ifndef CLIENT_TRANSFER_H
#define CLIENT_TRANSFER_H

#include <cstdint>
#include <string>

class Transfer {
private:
    std::string server_ip;
    uint16_t server_port;
    std::string client_name;
    std::string file_path;

public:
    Transfer(const std::string& path_to_file);

    std::string get_server_ip() const;
    uint16_t get_server_port() const ;
    std::string get_client_name() const;
    std::string get_file_path() const;
};



#endif //CLIENT_TRANSFER_H

#ifndef CLIENT_MEINFO_H
#define CLIENT_MEINFO_H
#include "../protocol/Bytes.h"
#include <string>
#include <array>

#include "ClientFile.h"

// a class which is dedicated for creating and managing the me.info file of a client
class MeInfo : public ClientFile {
private:
    std::string client_name;
    std::array<uint8_t, CLIENT_ID_BYTES> client_id;
    std::string private_key;

public:
    static constexpr const char* ME_INFO_PATH = "me.info";
    static constexpr size_t ME_INFO_LINES = 3;
    static constexpr size_t CLIENT_NAME_INDEX = 0;
    static constexpr size_t CLIENT_ID_INDEX = 1;
    static constexpr size_t PRIVATE_KEY_INDEX = 2;

    // write a new me.info after registering to the server
    MeInfo(const std::string& file_path, const std::string& client_name, const std::array<uint8_t, CLIENT_ID_BYTES>& client_id, const std::string& private_key);

    // read an existing me.info when client already exists
    MeInfo(const std::string& file_path);

    void save_me_info() const;
    void load_me_info();

    const std::string& get_client_name() const;
    const std::array<uint8_t, CLIENT_ID_BYTES>& get_client_id() const;
};

#endif //CLIENT_MEINFO_H

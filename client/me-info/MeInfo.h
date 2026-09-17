#ifndef CLIENT_MEINFO_H
#define CLIENT_MEINFO_H
#include "../protocol/Bytes.h"
#include <string>
#include <array>

class MeInfo {
private:
    std::string client_name;
    std::array<uint8_t, CLIENT_ID_BYTES> client_id;
    std::string private_key;

public:
    static constexpr const char* ME_INFO_PATH = "me.info";

    MeInfo(const std::string& client_name, const std::array<uint8_t, CLIENT_ID_BYTES>& client_id, const std::string& private_key);

    static bool does_me_info_exist(const std::string& me_info_path);

    void save_me_info(const std::string& me_info_path) const;

    const std::string& get_client_name() const;
    const std::array<uint8_t, CLIENT_ID_BYTES>& get_client_id() const;
};

#endif //CLIENT_MEINFO_H

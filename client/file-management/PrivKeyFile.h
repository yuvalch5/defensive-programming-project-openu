#ifndef CLIENT_PRIVKEY_H
#define CLIENT_PRIVKEY_H
#include "ClientFile.h"


class PrivKeyFile : public ClientFile {
public:
    static constexpr const char* PRIVATE_KEY_PATH = "priv.key";

    PrivKeyFile(const std::string& file_path);

    void save_private_key_file(const std::string& private_key) const;
    std::string load_private_key_file() const;
};


#endif //CLIENT_PRIVKEY_H

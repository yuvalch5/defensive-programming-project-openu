#ifndef CLIENT_PUBLICKEYREQUEST_H
#define CLIENT_PUBLICKEYREQUEST_H

#include <array>
#include <cstdint>
#include <string>
#include <vector>
#include "Request.h"

// request 826 - the client sends its name and its public key to the server
class PublicKeyRequest : public Request {
public:
    static constexpr size_t PUBLIC_KEY_BYTES = 160;
private:
    std::string name;
    std::array<uint8_t, PUBLIC_KEY_BYTES> public_key;
protected:
    std::vector<uint8_t> pack_fields() const override;
public:
    PublicKeyRequest(const std::string& name, const std::array<uint8_t, PUBLIC_KEY_BYTES>& public_key);
};

#endif //CLIENT_PUBLICKEYREQUEST_H

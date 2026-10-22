#ifndef CLIENT_AESKEYRESPONSE_H
#define CLIENT_AESKEYRESPONSE_H
#include <array>
#include <cstdint>
#include <vector>
#include "../protocol/Bytes.h"

// responses 1602 and 1605 - the server sends the client id and an encrypted AES key after receiving a public key or accepting a reconnection
class AesKeyResponse {
public:
    static constexpr size_t MAX_PAYLOAD_BYTES = 1024; // aes key size is not a const, create a bound for it for software defense


private:
    std::array<uint8_t, CLIENT_ID_BYTES> client_id;
    std::vector<uint8_t> encrypted_aes_key;

public:
    AesKeyResponse(const std::vector<uint8_t>& payload);

    std::array<uint8_t, CLIENT_ID_BYTES> get_client_id() const;
    std::vector<uint8_t> get_encrypted_aes_key() const;
};

#endif //CLIENT_AESKEYRESPONSE_H
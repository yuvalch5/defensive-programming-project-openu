#include "AesKeyResponse.h"

#include <algorithm>
#include <format>
#include <stdexcept>

AesKeyResponse::AesKeyResponse(const std::vector<uint8_t>& payload) {
    // Checking the size of the received aes key
    if (payload.size() <= CLIENT_ID_BYTES || payload.size() > MAX_PAYLOAD_BYTES) {
        throw std::invalid_argument(std::format("Invalid aes key payload size, got {}, expected min: {}, max: {}", payload.size(), CLIENT_ID_BYTES, MAX_PAYLOAD_BYTES));
    }


    // the first bytes hold the client id, everything after them is the encrypted AES key
    std::copy(payload.begin(), payload.begin() + CLIENT_ID_BYTES, client_id.begin());
    encrypted_aes_key.assign(payload.begin() + CLIENT_ID_BYTES, payload.end()); // move the key from the payload to the encrypted_aes_key field (save in memory)
}

std::array<uint8_t, CLIENT_ID_BYTES> AesKeyResponse::get_client_id() const {
    return client_id;
}

std::vector<uint8_t> AesKeyResponse::get_encrypted_aes_key() const {
    return encrypted_aes_key;
}
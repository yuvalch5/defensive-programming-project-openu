#include "PublicKeyRequest.h"

#include "Request.h"
#include "../protocol/Validation.h"
#include "../protocol/Bytes.h"

constexpr uint16_t PUBLIC_KEY_REQUEST_CODE = 826;
constexpr uint32_t NAME_BYTES = 255;
constexpr uint32_t PAYLOAD_BYTES = NAME_BYTES + PublicKeyRequest::PUBLIC_KEY_BYTES;

PublicKeyRequest::PublicKeyRequest(const std::string& name, const std::array<uint8_t, PUBLIC_KEY_BYTES>& public_key) : Request(PUBLIC_KEY_REQUEST_CODE, PAYLOAD_BYTES), name(name), public_key(public_key) {
    validate_client_name(name);
}

std::vector<uint8_t> PublicKeyRequest::pack_fields() const {
    std::vector<uint8_t> payload = bytes::pack_string_field(name, NAME_BYTES);

    payload.insert(payload.end(), public_key.begin(), public_key.end());

    return payload;
}
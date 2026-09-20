#include "ReconnectRequest.h"
#include "../protocol/Validation.h"
#include "../protocol/Bytes.h"

constexpr uint16_t RECONNECT_CODE = 827;
constexpr uint32_t PAYLOAD_BYTES = 255;

ReconnectRequest::ReconnectRequest(const std::string& name): Request(RECONNECT_CODE, PAYLOAD_BYTES), name(name) {
    validate_client_name(name);
}

std::vector<uint8_t> ReconnectRequest::pack_fields() const {
    return bytes::pack_string_field(name, PAYLOAD_BYTES);
}

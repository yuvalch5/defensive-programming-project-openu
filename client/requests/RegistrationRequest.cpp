#include "RegistrationRequest.h"
#include "../protocol/Validation.h"
#include "../protocol/Bytes.h"

#include <stdexcept>

constexpr uint16_t REGISTRATION_CODE = 825;
constexpr uint32_t PAYLOAD_BYTES = 255;

RegistrationRequest::RegistrationRequest(const std::string& name): Request(REGISTRATION_CODE, PAYLOAD_BYTES), name(name) {
    validate_client_name(name);
}


std::vector<uint8_t> RegistrationRequest::pack_fields() const {
    return bytes::pack_string_field(name, PAYLOAD_BYTES);
}
#include "RegistrationRequest.h"
#include "../protocol/Validation.h"

#include <stdexcept>

constexpr int PAYLOAD_BYTES = 255;

RegistrationRequest::RegistrationRequest(const std::string& name) : name(name) {
    validate_client_name(name);
}

std::vector<uint8_t> RegistrationRequest::pack_payload() const {
    std::vector<uint8_t> payload;

    for (char character : name) {
        payload.push_back(static_cast<uint8_t>(character));
    }

    payload.push_back(0);   // null terminator

    // pad with zeros in case the payload isn't exactly 255 bytes
    while (payload.size() < PAYLOAD_BYTES) {
        payload.push_back(0);   // padding
    }

    return payload;
}
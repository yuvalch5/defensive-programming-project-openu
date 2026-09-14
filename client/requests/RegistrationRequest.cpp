#include "RegistrationRequest.h"

#include <stdexcept>

constexpr int PAYLOAD_BYTES = 255;
constexpr int PAYLOAD_BYTES_WITHOUT_NULL_TERMINATOR = PAYLOAD_BYTES - 1;

RegistrationRequest::RegistrationRequest(const std::string& name) : name(name) {
    if (name.empty()) {
        throw std::invalid_argument("Client name is empty");
    }
    if (name.size() > PAYLOAD_BYTES_WITHOUT_NULL_TERMINATOR) {
        throw std::invalid_argument("Client name is too long");
    }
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
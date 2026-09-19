#include "RegistrationResponse.h"
#include "../protocol/Bytes.h"

#include <algorithm>
#include <format>
#include <stdexcept>
#include <string>

RegistrationResponse::RegistrationResponse(const std::vector<uint8_t>& payload) {
    if (payload.size() != CLIENT_ID_BYTES) {
        throw std::invalid_argument(std::format("Invalid registration response payload length, expected {} bytes, got {}", CLIENT_ID_BYTES, payload.size()));
    }

    std::copy(payload.begin(), payload.end(), client_id.begin());
}

std::array<uint8_t, CLIENT_ID_BYTES> RegistrationResponse::get_client_id() const {
    return client_id;
}
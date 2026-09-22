#include "ReceivedMessageResponse.h"
#include "../protocol/Bytes.h"

#include <algorithm>
#include <format>
#include <stdexcept>
#include <string>

ReceivedMessageResponse::ReceivedMessageResponse(const std::vector<uint8_t>& payload) {
    if (payload.size() != CLIENT_ID_BYTES) {
        throw std::invalid_argument(std::format("Invalid received message response payload length, expected {} bytes, got {}", CLIENT_ID_BYTES, payload.size()));
    }

    std::copy(payload.begin(), payload.end(), client_id.begin());
}

std::array<uint8_t, CLIENT_ID_BYTES> ReceivedMessageResponse::get_client_id() const {
    return client_id;
}

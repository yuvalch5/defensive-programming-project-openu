#include "Request.h"

#include <format>
#include <stdexcept>
#include <vector>

Request::Request(const uint16_t code, const uint32_t payload_size) : code(code), payload_size(payload_size) {}

uint32_t Request::get_payload_size() const {
    return payload_size;
}

uint16_t Request::get_code() const {
    return code;
}

std::vector<uint8_t> Request::pack_payload() const {
    std::vector<uint8_t> payload = pack_fields(); // packs the fields according to the specific implementation of the current request type

    // verifying the payload size is at the expected size
    if (payload.size() != payload_size) {
        throw std::logic_error(std::format("Request code {} packed {} bytes, expected {} bytes", code, payload.size(), payload_size));
    }

    return payload;
}

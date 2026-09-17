#include "ResponseHeader.h"
#include "../protocol/Bytes.h"

#include <stdexcept>

constexpr size_t  RESPONSE_HEADER_SIZE = 7;
constexpr uint8_t SERVER_VERSION = 3;
constexpr size_t VERSION_INDEX = 0;
constexpr size_t CODE_INDEX_START = 1;
constexpr size_t CODE_INDEX_END = 2;
constexpr size_t PAYLOAD_SIZE_INDEX_START = 3;
constexpr size_t PAYLOAD_SIZE_INDEX_END = 6;

ResponseHeader::ResponseHeader(const std::vector<uint8_t>& header_bytes) {
    if (header_bytes.size() != RESPONSE_HEADER_SIZE) {
        throw std::invalid_argument("Invalid response header length");
    }

    code = static_cast<uint16_t>(bytes::convert_bytes_to_number(header_bytes, CODE_INDEX_START, CODE_INDEX_END));
    payload_size = bytes::convert_bytes_to_number(header_bytes, PAYLOAD_SIZE_INDEX_START, PAYLOAD_SIZE_INDEX_END);
    version = header_bytes[VERSION_INDEX];

    if (version != SERVER_VERSION) {
        throw std::invalid_argument("Unexpected server version");
    }
}

uint8_t ResponseHeader::get_version() const {
    return version;
}

uint16_t ResponseHeader::get_code() const {
    return code;
}

uint32_t ResponseHeader::get_payload_size() const {
    return payload_size;
}
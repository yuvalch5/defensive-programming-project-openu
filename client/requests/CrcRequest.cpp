#include "CrcRequest.h"

#include "../protocol/Bytes.h"

constexpr uint32_t PAYLOAD_BYTES = 255;

CrcRequest::CrcRequest(const std::string& file_name, const uint16_t code) : Request(code, PAYLOAD_BYTES), file_name(file_name) {}

std::vector<uint8_t> CrcRequest::pack_fields() const {
    return bytes::pack_string_field(file_name, PAYLOAD_BYTES);
}

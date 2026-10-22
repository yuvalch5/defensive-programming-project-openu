#include "FileReceivedResponse.h"
#include "../protocol/Bytes.h"

#include <format>
#include <stdexcept>
#include <algorithm>

std::array<uint8_t, CLIENT_ID_BYTES> FileReceivedResponse::get_client_id() const {
    return client_id;
}

uint32_t FileReceivedResponse::get_content_size() const {
    return content_size;
}

std::string FileReceivedResponse::get_file_name() const {
    return file_name;
}

uint32_t FileReceivedResponse::get_crc() const {
    return crc;
}

FileReceivedResponse::FileReceivedResponse(const std::vector<uint8_t>& payload) {
    if (payload.size() != PAYLOAD_BYTES) {
        throw std::invalid_argument(std::format("Invalid payload size, expected {}, received {}", PAYLOAD_BYTES, payload.size()));
    }

    size_t current_byte = 0; // marks where the next field starts in the payload

    std::copy(payload.begin(), payload.begin() + CLIENT_ID_BYTES, client_id.begin());
    current_byte += CLIENT_ID_BYTES; // move to next field

    // the last index is included in the range, so the field's last byte is at current_byte + size - 1
    content_size = bytes::convert_bytes_to_number(payload, current_byte, current_byte + CONTENT_SIZE_BYTES - 1);
    current_byte += CONTENT_SIZE_BYTES;

    file_name = bytes::unpack_string_field(payload, current_byte, FILE_NAME_BYTES);
    current_byte += FILE_NAME_BYTES;

    crc = bytes::convert_bytes_to_number(payload, current_byte, current_byte + CRC_BYTES - 1);
}

#include "RequestHeader.h"
#include "../protocol/Bytes.h"

constexpr uint8_t CLIENT_VERSION = 3;
constexpr int PAYLOAD_SIZE_BYTES = 4;

RequestHeader::RequestHeader(std::array<uint8_t, CLIENT_ID_BYTES> client_id, uint16_t code, uint32_t payload_size): client_id(client_id), version(CLIENT_VERSION), code(code), payload_size(payload_size) {}

// builds the request header of each request made by the client according to the protocol in maman06
std::vector<uint8_t> RequestHeader::pack_header() const {
    std::vector<uint8_t> header;

    // Add the client_id bytes to the header
    for (uint8_t byte : client_id) {
        header.push_back(byte);
    }

    // add the version byte to the header
    header.push_back(version);

    // add the code bytes to the header in little endian
    header.push_back(static_cast<uint8_t>(code % MAX_BYTE_SIZE));
    header.push_back(static_cast<uint8_t>(code / MAX_BYTE_SIZE));

    // add the payload size bytes to the header in little endian
    uint32_t current_payload_size = payload_size;
    for (int i = 0; i < PAYLOAD_SIZE_BYTES; i++) {
        header.push_back(static_cast<uint8_t>(current_payload_size % MAX_BYTE_SIZE));
        current_payload_size = current_payload_size / MAX_BYTE_SIZE;
    }

    return header;
}

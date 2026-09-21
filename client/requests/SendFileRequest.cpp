#include "SendFileRequest.h"
#include "../protocol/Bytes.h"

constexpr uint16_t SEND_FILE_CODE = 828;

SendFileRequest::SendFileRequest(uint32_t content_size, uint32_t original_size, uint16_t packet_number, uint16_t total_packets, const std::string& file_name, const std::vector<uint8_t>& packet_content)
    : Request(SEND_FILE_CODE, static_cast<uint32_t>(FIXED_FIELDS_SUM_BYTES + packet_content.size())), // The payload size is not fixed, so it needs to be calculated based on the current packet size
      content_size(content_size),
      original_size(original_size),
      packet_number(packet_number),
      total_packets(total_packets),
      file_name(file_name),
      packet_content(packet_content) {}



std::vector<uint8_t> SendFileRequest::pack_fields() const {
    std::vector<uint8_t> payload;

    // append the fields at the required order in the maman's requirements
    bytes::append_field(payload, bytes::pack_numeric_field(content_size, CONTENT_FILE_SIZE_BYTES));
    bytes::append_field(payload, bytes::pack_numeric_field(original_size, ORIGINAL_FILE_SIZE_BYTES));
    bytes::append_field(payload, bytes::pack_numeric_field(packet_number, PACKET_NUMBER_BYTES));
    bytes::append_field(payload, bytes::pack_numeric_field(total_packets, TOTAL_PACKETS_BYTES));
    bytes::append_field(payload, bytes::pack_string_field(file_name, FILE_NAME_BYTES));
    bytes::append_field(payload, packet_content);

    return payload;
}

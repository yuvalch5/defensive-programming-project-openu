#ifndef CLIENT_FILERECEIVEDRESPONSE_H
#define CLIENT_FILERECEIVEDRESPONSE_H
#include <array>
#include <cstdint>
#include <string>
#include <vector>
#include "../protocol/Bytes.h"

// response 1603 - the server received the file sent by the client and sends back to the client a calculated CRC
class FileReceivedResponse {
public:
    static constexpr size_t CONTENT_SIZE_BYTES = 4;
    static constexpr size_t FILE_NAME_BYTES = 255;
    static constexpr size_t CRC_BYTES = 4;
    static constexpr size_t PAYLOAD_BYTES = CLIENT_ID_BYTES + CONTENT_SIZE_BYTES + FILE_NAME_BYTES + CRC_BYTES; // 279 bytes

private:
    std::array<uint8_t, CLIENT_ID_BYTES> client_id;
    uint32_t content_size;
    std::string file_name;
    uint32_t crc;

public:
    FileReceivedResponse(const std::vector<uint8_t>& payload);

    std::array<uint8_t, CLIENT_ID_BYTES> get_client_id() const;
    uint32_t get_content_size() const;
    std::string get_file_name() const;
    uint32_t get_crc() const;
};

#endif //CLIENT_FILERECEIVEDRESPONSE_H
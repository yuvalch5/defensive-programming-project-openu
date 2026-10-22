#ifndef CLIENT_SENDFILEREQUEST_H
#define CLIENT_SENDFILEREQUEST_H

#include <cstdint>
#include <string>
#include <vector>
#include "Request.h"

// represents a single packet in request 828
// To send the full file the program uses objects of this class several times until the full file is sent
class SendFileRequest : public Request {
private:
    static constexpr size_t CONTENT_FILE_SIZE_BYTES = 4;
    static constexpr size_t ORIGINAL_FILE_SIZE_BYTES = 4;
    static constexpr size_t PACKET_NUMBER_BYTES = 2;
    static constexpr size_t TOTAL_PACKETS_BYTES = 2;
    static constexpr size_t FILE_NAME_BYTES = 255;
    static constexpr size_t FIXED_FIELDS_SUM_BYTES = CONTENT_FILE_SIZE_BYTES + ORIGINAL_FILE_SIZE_BYTES + PACKET_NUMBER_BYTES + TOTAL_PACKETS_BYTES + FILE_NAME_BYTES; // the full size of all the fixed sized fields summed together
    uint32_t content_size; // the size of the full file after encryption
    uint32_t original_size; // the size of the full file before encryption
    uint16_t packet_number; // number of current packet out of all packets
    uint16_t total_packets; // the amount of all packets which are being sent
    std::string file_name; // name of the file which is being sent
    std::vector<uint8_t> packet_content; // the actual data the packet carries

protected:
    std::vector<uint8_t> pack_fields() const override;

public:
    SendFileRequest(uint32_t content_size, uint32_t original_size, uint16_t packet_number, uint16_t total_packets, const std::string& file_name, const std::vector<uint8_t>& packet_content);
};

#endif //CLIENT_SENDFILEREQUEST_H
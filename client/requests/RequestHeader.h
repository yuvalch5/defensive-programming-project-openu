#ifndef CLIENT_REQUESTHEADER_H
#define CLIENT_REQUESTHEADER_H
#include <cstdint>
#include <array>
#include <vector>

#include "../protocol/Bytes.h"

// represent the request header of each request sent by the client
class RequestHeader {
private:
    // client_id is a label, it should keep it's original order when sending it to the server so it is saved as an array
    std::array<uint8_t, CLIENT_ID_BYTES> client_id;
    uint8_t  version;
    uint16_t code;
    uint32_t payload_size;

public:
    RequestHeader(std::array<uint8_t, CLIENT_ID_BYTES> client_id, uint16_t code, uint32_t payload_size);

    std::vector<uint8_t> pack_header() const;

};


#endif //CLIENT_REQUESTHEADER_H

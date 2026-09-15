#ifndef CLIENT_RESPONSEHEADER_H
#define CLIENT_RESPONSEHEADER_H
#include <cstdint>
#include <vector>

class ResponseHeader {
private:
    uint8_t version;
    uint16_t code;
    uint32_t payload_size;
public:
    ResponseHeader(const std::vector<uint8_t>& header_bytes);

    uint8_t get_version() const;

    uint16_t get_code() const;

    uint32_t get_payload_size() const;
};


#endif //CLIENT_RESPONSEHEADER_H

#ifndef CLIENT_REQUEST_H
#define CLIENT_REQUEST_H
#include <cstdint>
#include <vector>

class Request {
protected:
    uint16_t code;
    uint32_t payload_size;

    virtual std::vector<uint8_t> pack_fields() const = 0;

public:
    Request(uint16_t code, uint32_t payload_size);
    virtual ~Request() = default;

    uint16_t get_code() const;
    uint32_t get_payload_size() const;

    std::vector<uint8_t> pack_payload() const;
};



#endif //CLIENT_REQUEST_H

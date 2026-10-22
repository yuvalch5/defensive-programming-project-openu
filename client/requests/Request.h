#ifndef CLIENT_REQUEST_H
#define CLIENT_REQUEST_H
#include <cstdint>
#include <vector>

// a parent class which represents a request and its fields, for when a client sends a request to the server
// each specific request from maman06 inherits from this class for its specific requirements
class Request {
protected:
    // code and payload_size fields are shared by all request types
    uint16_t code;
    uint32_t payload_size;

    virtual std::vector<uint8_t> pack_fields() const = 0; // each request is slightly different and needs a different implementation for packing its fields

public:
    Request(uint16_t code, uint32_t payload_size);
    virtual ~Request() = default;

    uint16_t get_code() const;
    uint32_t get_payload_size() const;

    std::vector<uint8_t> pack_payload() const;
};



#endif //CLIENT_REQUEST_H

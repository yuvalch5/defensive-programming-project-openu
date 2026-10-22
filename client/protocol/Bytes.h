#ifndef CLIENT_BYTES_H
#define CLIENT_BYTES_H

#include <cstdint>
#include <string>
#include <vector>

constexpr uint32_t MAX_BYTE_SIZE = 256;
constexpr size_t CLIENT_ID_BYTES = 16;

// Concentrates functions and helpers for working with bytes (for sending and receiving fields in the network or for writing into files or reading from files)
namespace bytes {
    uint32_t convert_bytes_to_number(const std::vector<uint8_t>& bytes, size_t from_index, size_t to_index);
    std::string convert_bytes_to_hex(const std::vector<uint8_t>& data);

    // packs strings into bytes according to the field size
    std::vector<uint8_t> pack_string_field(const std::string& string_value, const size_t field_size);

    std::vector<uint8_t> convert_hex_to_bytes(const std::string& hex_text);

    std::vector<uint8_t> pack_numeric_field(uint32_t numeric_value, const size_t field_size);

    void append_field(std::vector<uint8_t>& payload, const std::vector<uint8_t>& field);

    std::string unpack_string_field(const std::vector<uint8_t>& data, const size_t from_index, const size_t field_size);
}

#endif //CLIENT_BYTES_H

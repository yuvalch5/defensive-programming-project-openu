#ifndef CLIENT_BYTES_H
#define CLIENT_BYTES_H

#include <cstdint>
#include <vector>

constexpr uint32_t MAX_BYTE_SIZE = 256;

uint32_t convert_bytes_to_number(const std::vector<uint8_t>& bytes, size_t from_index, size_t to_index);

#endif //CLIENT_BYTES_H

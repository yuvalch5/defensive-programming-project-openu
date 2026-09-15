#include "Bytes.h"
#include <stdexcept>

uint32_t convert_bytes_to_number(const std::vector<uint8_t>& bytes, size_t from_index, size_t to_index) {
    if (to_index >= bytes.size() || from_index > to_index) {
        throw std::out_of_range("Invalid byte range");
    }

    uint32_t result = 0;
    uint32_t multiplier = 1;

    for (size_t i = from_index; i <= to_index; i++) {
        result += bytes[i] * multiplier;
        multiplier *= MAX_BYTE_SIZE;
    }

    return result;
}
#include "Bytes.h"

#include <format>
#include <stdexcept>

uint32_t bytes::convert_bytes_to_number(const std::vector<uint8_t>& bytes, const size_t from_index, const size_t to_index) {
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
};

std::string bytes::convert_bytes_to_hex(const std::vector<uint8_t>& data) {
    std::string result;

    for (uint8_t byte : data) {
        // x - show in hexadecimal
        // 2 - minimum width of 2 digits, if less then 2 digits use padding
        // 0 - padding is done with zeros
        result += std::format("{:02x}", byte);
    }

    return result;
}

std::vector<uint8_t> bytes::pack_string_field(const std::string& value, const size_t field_size) {
    if (value.size() >= field_size) {
        throw std::invalid_argument("String value is too long for the field, cannot add a null terminator");
    }

    std::vector<uint8_t> field;

    for (const char character : value) {
        field.push_back(static_cast<uint8_t>(character));
    }

    field.push_back(0);

    // Pad with zeros each bytes which is not in use
    while (field.size() < field_size) {
        field.push_back(0);
    }

    return field;
}

#include "Bytes.h"

#include <format>
#include <stdexcept>

constexpr size_t HEX_CHARS_PER_BYTE = 2;
constexpr size_t HEX_BASE = 16;

// takes bytes in little endian and converts them back to a number
uint32_t bytes::convert_bytes_to_number(const std::vector<uint8_t>& bytes, const size_t from_index, const size_t to_index) {
    if (to_index >= bytes.size() || from_index > to_index || to_index - from_index >= sizeof(uint32_t)) {
        throw std::out_of_range("Invalid byte range");
    }

    uint32_t result = 0;
    uint32_t multiplier = 1; // the i'th iteration is 256^i (first iteration is 256^0 = 1)

    for (size_t i = from_index; i <= to_index; i++) {
        result += bytes[i] * multiplier;
        multiplier *= MAX_BYTE_SIZE;
    }

    return result;
}

// a function that converts bytes to hexadecimal text for saving them in a file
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

// packing a string field as bytes for when sending a string through the network
std::vector<uint8_t> bytes::pack_string_field(const std::string& string_value, const size_t field_size) {
    if (string_value.size() >= field_size) {
        throw std::invalid_argument("String value is too long for the field, cannot add a null terminator");
    }

    std::vector<uint8_t> field;

    for (const char character : string_value) {
        field.push_back(static_cast<uint8_t>(character));
    }

    field.push_back(0); // appending the null terminator

    // Pad with zeros each bytes which is not in use
    while (field.size() < field_size) {
        field.push_back(0);
    }

    return field;
}

// converts a hex text to bytes
// each 2 hex text chars are equal to 1 bytes, so the amount of hex text chars must be even
std::vector<uint8_t> bytes::convert_hex_to_bytes(const std::string& hex_text) {
    std::vector<uint8_t> result;

    // Check that the text's length is even
    if (hex_text.size() % HEX_CHARS_PER_BYTE != 0) {
        throw std::invalid_argument(std::format("Hex text length must be even, got {}", hex_text.size()));
    }

    for (size_t i = 0; i < hex_text.size(); i += HEX_CHARS_PER_BYTE) {
        std::string two_characters = hex_text.substr(i, HEX_CHARS_PER_BYTE); // take the next 2 characters from the text
        uint8_t byte = static_cast<uint8_t>(std::stoul(two_characters, nullptr, HEX_BASE)); // convert the 2 characters to a number in hex base (16), and cast into a single byte (uint8_t)
        result.push_back(byte);
    }

    return result;
}

// packs a numeric field as bytes for sending it through the network
std::vector<uint8_t> bytes::pack_numeric_field(uint32_t numeric_value, const size_t field_size) {
    std::vector<uint8_t> result_in_bytes;
    uint32_t remaining = numeric_value;

    for (size_t i = 0; i < field_size; i++) {
        result_in_bytes.push_back(static_cast<uint8_t>(remaining % MAX_BYTE_SIZE));
        remaining /= MAX_BYTE_SIZE;
    }

    // There is a remainder after finishing all the iterations, which means that the numeric value is too large for the field
    if (remaining != 0) {
        throw std::invalid_argument("Numeric value is too long for the field");
    }

    return result_in_bytes;
}

// Appends a field of bytes into a bytes vector
// Specifically used in the case of sending a file in packets
void bytes::append_field(std::vector<uint8_t>& payload, const std::vector<uint8_t>& field) {
    payload.insert(payload.end(), field.begin(), field.end());
}

// unpacks a string field that was received from the network
std::string bytes::unpack_string_field(const std::vector<uint8_t>& data, const size_t from_index, const size_t field_size) {
    size_t read_upper_bound = from_index + field_size;

    // cannot read outside of the bound of the vector
    if (read_upper_bound > data.size()) {
        throw std::out_of_range("String field exceeds the data length");
    }

    std::string result_name;

    for (size_t i = from_index; i < read_upper_bound; i++) {
        // found the null terminator
        if (data[i] == 0) {
            return result_name;
        }

        // concat the current char to the name
        result_name += static_cast<char>(data[i]);
    }

    // no null terminator found
    throw std::invalid_argument("Could not find a null terminator in the string field");
}


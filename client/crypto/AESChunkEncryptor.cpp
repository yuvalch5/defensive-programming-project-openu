#include "AESChunkEncryptor.h"

#include <aes.h>
#include <format>
#include <stdexcept>
#include <modes.h>
#include <filters.h>

// validates the key before it reaches the cipher, and hands it over as raw bytes
static const CryptoPP::byte* validate_aes_key_size(const std::string& aes_key) {
    if (aes_key.size() != AESChunkEncryptor::AES_KEY_BYTES) {
        throw std::invalid_argument(std::format("AES key must be {} bytes, got {}", AESChunkEncryptor::AES_KEY_BYTES, aes_key.size()));
    }
    return reinterpret_cast<const CryptoPP::byte*>(aes_key.data());
}

// constructor
AESChunkEncryptor::AESChunkEncryptor(const std::string& aes_key)
    : aes_encryption(validate_aes_key_size(aes_key), AES_KEY_BYTES),
      cbc_encryption(aes_encryption, iv),
      filter(cbc_encryption, new CryptoPP::StringSink(encrypted)) {}

// empties the filter for the next chunk
std::vector<uint8_t> AESChunkEncryptor::take_encrypted() {
    std::vector<uint8_t> result(encrypted.begin(), encrypted.end()); // copy encrypted bytes into the result
    encrypted.clear(); // clear the encryption buffer
    return result; // return the result
}

// closes the stream, adds padding and returns the last bytes
std::vector<uint8_t> AESChunkEncryptor::finish() {
    filter.MessageEnd(); // no more data - end the chunk encryption and add the padding
    return take_encrypted();
}

// calculates the size of an encrypted block of data, including padding
// There is always padding to a full block and adds at least one byte of padding, to signal the decryptor the end of the real encrypted data and prevent deleting it
uint32_t AESChunkEncryptor::calculate_encrypted_size(uint32_t original_size) {
    constexpr uint32_t block_size = CryptoPP::AES::BLOCKSIZE; // The block size is 16 bytes in CryptoPP

    // The amount of full blocks that were filled
    const uint32_t full_blocks = original_size / block_size;

    // one extra block for the leftover bytes and padding, or just padding
    const uint32_t total_blocks = full_blocks + 1;

    return total_blocks * block_size;
}


// Inserts a data chunk into the stream and returns the encrypted bytes
std::vector<uint8_t> AESChunkEncryptor::encrypt_chunk(const std::vector<uint8_t>& chunk) {
    filter.Put(chunk.data(), chunk.size());
    return take_encrypted();
}


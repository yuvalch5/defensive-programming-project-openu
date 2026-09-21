#ifndef CLIENT_AESCHUNKENCRYPTOR_H
#define CLIENT_AESCHUNKENCRYPTOR_H

#include <aes.h>
#include <filters.h>
#include <modes.h>

#include <cstdint>
#include <string>
#include <vector>

// Used the code in AESWrapper::encrypt, and repurposed it to a class so it can be used to send encrypted file data in chunks
class AESChunkEncryptor {
public:
    static constexpr size_t AES_KEY_BYTES = 32;

private:
    CryptoPP::byte iv[CryptoPP::AES::BLOCKSIZE] = { 0 }; // iv block initialized with zeroes
    CryptoPP::AES::Encryption aes_encryption; // the aes encryptor
    CryptoPP::CBC_Mode_ExternalCipher::Encryption cbc_encryption; //
    std::string encrypted; // the buffer that accumulates the encrypted bytes
    CryptoPP::StreamTransformationFilter filter; // turns raw bytes into encrypted blocks
    std::vector<uint8_t> take_encrypted();

public:
    AESChunkEncryptor(const std::string& aes_key);

    std::vector<uint8_t> encrypt_chunk(const std::vector<uint8_t>& chunk);
    std::vector<uint8_t> finish();

    static uint32_t calculate_encrypted_size(uint32_t original_size);
};

#endif //CLIENT_AESCHUNKENCRYPTOR_H
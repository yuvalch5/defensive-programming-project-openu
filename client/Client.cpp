#include "Client.h"
#include <string>
#include <boost/asio/connect.hpp>
#include <boost/asio/read.hpp>
#include <boost/asio/write.hpp>
#include <algorithm>
#include <filesystem>
#include <stdexcept>
#include <format>
#include <fstream>

#include "checksum/cksum.h"
#include "crypto/AESChunkEncryptor.h"
#include "crypto/Base64Wrapper.h"
#include "file-management/MeInfo.h"
#include "file-management/PrivKeyFile.h"
#include "requests/PublicKeyRequest.h"
#include "requests/RegistrationRequest.h"
#include "requests/RequestHeader.h"
#include "responses/AesKeyResponse.h"
#include "responses/RegistrationResponse.h"
#include "protocol/ResponseCodes.h"
#include "requests/CrcRequest.h"
#include "requests/ReconnectRequest.h"
#include "requests/SendFileRequest.h"
#include "responses/FileReceivedResponse.h"
#include "responses/ReceivedMessageResponse.h"

Client::Client(const std::string& transfer_file_path) : transfer(transfer_file_path), socket(io_context) {
    const PrivKeyFile priv_key_file(PrivKeyFile::PRIVATE_KEY_PATH);

    if (priv_key_file.does_file_exist()) {
        rsa_private = std::make_unique<RSAPrivateWrapper>(Base64Wrapper::decode(priv_key_file.load_private_key_file())); // client is already registered - use key in priv.key file
    } else {
        rsa_private = std::make_unique<RSAPrivateWrapper>(); // client is not registered yet, generate a new pair of keys
    }

    connect(); // client always attempts to connect to the server
}

std::vector<std::string> Client::get_file_paths() const {
    return transfer.get_file_paths();
}

void Client::connect() {
    const std::string address = transfer.get_server_ip();
    const std::string port = std::to_string(transfer.get_server_port());

    boost::asio::ip::tcp::resolver resolver(io_context);
    boost::asio::connect(socket, resolver.resolve(address, port));
}

// packs the request header and the request payload into one buffer and sends it to the server
void Client::send_request(const Request& request) {
    const RequestHeader header(client_id, request.get_code(), request.get_payload_size());

    std::vector<uint8_t> message = header.pack_header();
    std::vector<uint8_t> payload = request.pack_payload();
    message.insert(message.end(), payload.begin(), payload.end());

    boost::asio::write(socket, boost::asio::buffer(message));
}

// reads the response header, it declares how many payload bytes follow
ResponseHeader Client::receive_response_header() {
    std::vector<uint8_t> header_bytes(ResponseHeader::RESPONSE_HEADER_BYTES);
    boost::asio::read(socket, boost::asio::buffer(header_bytes));
    return ResponseHeader(header_bytes);
}

// Defend the program - refuse a payload size that is too large before allocating memory for it
std::vector<uint8_t> Client::receive_payload(uint32_t payload_size) {
    if (payload_size > MAX_PAYLOAD_BYTES) {
        throw std::invalid_argument(std::format("Server declared a payload of {} bytes, the maximum is {}", payload_size, MAX_PAYLOAD_BYTES));
    }

    std::vector<uint8_t> payload(payload_size);
    boost::asio::read(socket, boost::asio::buffer(payload));
    return payload;
}

// REGISTRATION REQUEST HANDLER - sends a registration request and saves the client id received from the server
void Client::register_client() {
    // build the registration request - the client id is zeroed, the server ignores it on code 825
    const RegistrationRequest registration(transfer.get_client_name());

    // read the 7 byte response header, it declares how many payload bytes follow
    const ResponseHeader response_header = send_request_and_get_header(registration);

    if (response_header.get_code() != RESPONSE_CODES::REGISTRATION_SUCCESS) {
        throw std::runtime_error("Registration was refused by the server");
    }

    // Defend the program - check that the payload size is not too large or too small before handling it
    if (response_header.get_payload_size() != CLIENT_ID_BYTES) {
        throw std::invalid_argument("Invalid registration response payload size");
    }

    // registration succeeded - read the new client id and store the client identity
    const RegistrationResponse registration_response(receive_payload(response_header.get_payload_size()));
    client_id = registration_response.get_client_id();

    std::cout << "Registered successfully, client id: " << bytes::convert_bytes_to_hex(std::vector<uint8_t>(client_id.begin(), client_id.end())) << std::endl;
}

// PRIVATE AND PUBLIC KEY EXCHANGE HANDLER - sends the client's public key to the server and receives an encrypted aes key in return
void Client::exchange_keys() {
    // get the public key
    std::string public_key_string = rsa_private->getPublicKey();

    // check that the string is the same size as the expected public key bytes
    if (public_key_string.size() != PublicKeyRequest::PUBLIC_KEY_BYTES) {
        throw std::runtime_error("Unexpected public key size");
    }

    // copy the generated public key string to the public key array
    std::array<uint8_t, PublicKeyRequest::PUBLIC_KEY_BYTES> public_key{};
    std::copy(public_key_string.begin(), public_key_string.end(), public_key.begin());

    // build request 826
    const PublicKeyRequest public_key_request(transfer.get_client_name(), public_key);

    // send it on the same open connection and read the response to request 826
    const ResponseHeader response_header = send_request_and_get_header(public_key_request);

    if (response_header.get_code() != RESPONSE_CODES::AES_KEY_SENT) {
        throw std::runtime_error("Server did not send an AES key");
    }

    // the payload size is validated inside AesKeyResponse
    const AesKeyResponse aes_key_response(receive_payload(response_header.get_payload_size()));

    // decrypt the aes key with the private rsa key that generated the public one (the aes key was encrypted at the server and can only be decrypted by the private key that was generated earlier at the client)
    std::vector<uint8_t> encrypted = aes_key_response.get_encrypted_aes_key();
    aes_key = rsa_private->decrypt(std::string(encrypted.begin(), encrypted.end()));

    std::cout << "Got an encrypted AES key from the server and decrypted it with the private RSA key" << std::endl;

    // get the private key from the generated rsa key and encode it in base 64 (according to the project's specifications)
    const std::string encoded_private_key = Base64Wrapper::encode(rsa_private->getPrivateKey());

    // add client name, client id and private key to me.info
    const MeInfo me_info(MeInfo::ME_INFO_PATH, transfer.get_client_name(), client_id, encoded_private_key);
    me_info.save_me_info();

    // Create a new priv.key file and insert the private key inside it
    const PrivKeyFile priv_key_file(PrivKeyFile::PRIVATE_KEY_PATH);
    priv_key_file.save_private_key_file(encoded_private_key);
}

// handles the reconnection of a client to the server if the client is already registered to the server and returns true
// if the client cannot be recognized it has to be registered again as a new client and the function returns false
// This is determined by its me.info file - if it has a me.info files and the server recognizes the client, it only needs to be reconnected
bool Client::reconnect() {
    // load and read the info from the me.info file
    MeInfo me_info(MeInfo::ME_INFO_PATH);
    me_info.load_me_info();

    // send a reconnect request to the server with the client's id
    client_id = me_info.get_client_id();
    const ReconnectRequest reconnect_request(me_info.get_client_name());

    const ResponseHeader response_header = send_request_and_get_header(reconnect_request);

    // if the server refuses to reconnect the client when it cannot be recognized, the client has to register again as a new client
    if (response_header.get_code() == RESPONSE_CODES::RECONNECT_FAIL) {
        std::cout << "The server refused the reconnection attempt, registering again as a new client" << std::endl;
        receive_payload(response_header.get_payload_size());
        return false;
    }

    if (response_header.get_code() != RESPONSE_CODES::RECONNECT_SUCCESS) {
        throw std::runtime_error("Reconnection request was refused by the server");
    }

    // get the response from the server with the encrypted aes key
    const AesKeyResponse aes_key_response(receive_payload(response_header.get_payload_size()));

    // extract the encrypted aes key from the response and decrypt it
    const std::vector<uint8_t> encrypted = aes_key_response.get_encrypted_aes_key();
    aes_key = rsa_private->decrypt(std::string(encrypted.begin(), encrypted.end()));

    std::cout << "Reconnected successfully client '" << me_info.get_client_name() << "'" << std::endl;

    return true; // reconnection succeeded
}

// Send the file in multiple packets (instead of sending the full file all at once)
void Client::send_file_packets(const std::string& file_content, const uint32_t original_size, const uint32_t content_size, const uint32_t total_packets, const std::string& file_name) {
    // use the AESChunkEncryptor to send the file in chunks
    AESChunkEncryptor encryptor(aes_key);
    uint32_t bytes_sent = 0;

    for (uint32_t packet_number = 1; packet_number <= total_packets; packet_number++) {
        const uint32_t bytes_left = original_size - bytes_sent;
        const uint32_t bytes_to_read = std::min(CHUNK_BYTES_SIZE, bytes_left); // if there is less then 4096 bytes left to read, this amount will be read instead of 4096 bytes

        std::string chunk; // the chunk that will be encrypted and sent in the current packet
        chunk.assign(file_content, bytes_sent, bytes_to_read); // take the next 4096 (or the leftover) bytes out of the buffer
        bytes_sent += bytes_to_read; // advance to the next bytes in the file

        std::vector<uint8_t> encrypted_chunk = encryptor.encrypt_chunk(std::vector<uint8_t>(chunk.begin(), chunk.end())); // encrypt the current chunk with AES

        // the last packet closes the stream and adds padding (via encryptor.finish() )
        if (packet_number == total_packets) {
            bytes::append_field(encrypted_chunk, encryptor.finish());
        }

        // send the chunk
        const SendFileRequest file_request(content_size, original_size, static_cast<uint16_t>(packet_number), static_cast<uint16_t>(total_packets), file_name, encrypted_chunk);
        send_request(file_request);
    }
}

// checking if the crc of the client and the server match, reporting the result to the server, and returning a boolean value based on the result of the comparison (true is the same, else false)
bool Client::report_crc_result(const std::string& file_name, const uint32_t client_crc, const uint32_t server_crc, const uint32_t attempt) {
    uint16_t crc_result_code = CRC_VALID_CODE; // Default for when the result is valid

    const bool does_crc_match = (client_crc == server_crc);

    // crc failed - check if can resend again or give up if it is the fourth attempt
    if (!does_crc_match) {
        crc_result_code = (attempt == MAX_SEND_ATTEMPTS) ? CRC_INVALID_GIVE_UP_CODE : CRC_INVALID_AND_RESEND_CODE;
    }

    const CrcRequest crc_request(file_name, crc_result_code);

    // the server answers with 1604 only in response to requests 900 and 902
    if (crc_result_code == CRC_INVALID_AND_RESEND_CODE) {
        send_request(crc_request);
    }
    else {
        const ResponseHeader crc_response_header = send_request_and_get_header(crc_request);

        if (crc_response_header.get_code() != RESPONSE_CODES::MESSAGE_RECEIVED) {
            throw std::runtime_error("No message received response was sent by the server");
        }


        const ReceivedMessageResponse received_message_response(receive_payload(crc_response_header.get_payload_size()));

        if (received_message_response.get_client_id() != client_id) {
            throw std::runtime_error("client_id received from the received message response does not match the current client_id");
        }
    }

    return does_crc_match;
}


// SEND FILE REQUEST HANDLER - encrypts the file and sends it to the server in packets
void Client::send_file(const std::string& file_path) {
    // Opening the file in binary mode (both because the type of content inside of it is unknown and the data sent through the network is in bytes anyway)
    std::ifstream file(file_path, std::ios::binary);

    if (!file.is_open()) {
        throw std::runtime_error(std::format("Could not open the file '{}', so it could not be sent", file_path));
    }

    // using uintmax_t allow to check the file size before converting it to uint32_t
    // this way even if the size of the file is invalid, the program can catch it and throw an exception
    const uintmax_t file_size = std::filesystem::file_size(file_path);

    // program defense - check that the size of the file cannot be larger then the upper bound i have set
    if (file_size > MAX_FILE_BYTES) {
        throw std::runtime_error(std::format("File '{}' is too large, expected max of {} bytes, got {} bytes", file_path, MAX_FILE_BYTES, file_size));
    }

    // if the file size is valid:
    const uint32_t original_size = static_cast<uint32_t>(file_size); // cast to uint32_t

    const uint32_t content_size = AESChunkEncryptor::calculate_encrypted_size(original_size); // calculate the size of the sent content after the encryption, including padding

    const uint32_t full_packets = original_size / CHUNK_BYTES_SIZE; // calculate the amount of full packets before adding padding

    // a partial chunk at the end still needs to fill a packet of its own with padding
    const uint32_t has_leftover = (original_size % CHUNK_BYTES_SIZE != 0) ? 1 : 0;


    // an empty file is sent as one packet that contains only the padding
    const uint32_t total_packets = std::max<uint32_t>(1, full_packets + has_leftover); // only 1 packet if file is empty, else send the amount of full packets + 1 more packet is there is a partial packet


    // remove the path prefix from the file name, as the server saves only the filename
    const std::string file_name = std::filesystem::path(file_path).filename().string();

    std::cout << "Sending '" << file_name << "' [" << original_size << " bytes] in " << total_packets << " packets" << std::endl;

    // read the file for calculating crc for the file before starting to send it to the server
    std::string file_content(original_size, '\0');
    file.read(file_content.data(), original_size);

    if (!file) {
        throw std::runtime_error(std::format("Could not read the full content of file '{}'", file_path));
    }

    // gets the client's crc
    const uint32_t client_crc = static_cast<uint32_t>(memcrc(file_content.data(), file_content.size()));

    std::cout << "Client calculated CRC: " << client_crc << std::endl;

    // retry loop for sending the file (up to 4 times until giving up)
    for (uint32_t attempt = 1; attempt <= MAX_SEND_ATTEMPTS ; attempt++) {
        send_file_packets(file_content, original_size, content_size, total_packets, file_name);

        // server answers after the last packet
        const ResponseHeader response_header = receive_response_header();

        if (response_header.get_code() == RESPONSE_CODES::GENERAL_ERROR) {
            std::cout << "server responded with an error" << std::endl;
            continue;
        }

        if (response_header.get_code() != RESPONSE_CODES::FILE_RECEIVED) {
            throw std::runtime_error("No received file response was sent by the server");
        }

        // server response for getting the file
        const FileReceivedResponse file_received_response(receive_payload(response_header.get_payload_size()));

        std::cout << "Server received '" << file_received_response.get_file_name() << "', CRC: " << file_received_response.get_crc() << std::endl;

        // comparing the clien't and server's crc, which should be the same
        const bool does_crc_match = report_crc_result(file_name, client_crc, file_received_response.get_crc(), attempt);

        if (does_crc_match) {
            std::cout << "The file '" << file_name << "' was verified by the server" << std::endl;
            return;
        }

        std::cout << "Attempt " << attempt << " out of " << MAX_SEND_ATTEMPTS << " failed for the file '" << file_name << "'" << std::endl;
    }
    throw std::runtime_error(std::format("Fatal: The file '{}' failed to be sent after {} attempts", file_name, MAX_SEND_ATTEMPTS));
}

// sends a request and returns the response header the was received from the server
// a general error from the server makes the client send the request again up to 3 times
ResponseHeader Client::send_request_and_get_header(const Request& request) {
    // retry loop (up to 3 times)
    for (uint32_t attempt = 1; attempt <= MAX_REQUEST_ATTEMPTS; attempt++) {
        send_request(request);
        const ResponseHeader response_header = receive_response_header();

        if (response_header.get_code() != RESPONSE_CODES::GENERAL_ERROR && response_header.get_code() != RESPONSE_CODES::REGISTRATION_FAIL) {
            return response_header;
        }

        std::cout << "server responded with an error" << std::endl;

        // responses 1601 and 1607 must have an empty payload
        if (response_header.get_payload_size() != 0) {
            throw std::runtime_error("Error response must have an empty payload");
        }
    }

    throw std::runtime_error(std::format("Fatal: The server responded with an error {} times for request code {}, giving up", MAX_REQUEST_ATTEMPTS, request.get_code()));
}


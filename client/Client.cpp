#include "Client.h"
#include <string>
#include <boost/asio/connect.hpp>
#include <boost/asio/read.hpp>
#include <boost/asio/write.hpp>
#include <algorithm>
#include <stdexcept>
#include <format>

#include "crypto/Base64Wrapper.h"
#include "file-management/MeInfo.h"
#include "file-management/PrivKeyFile.h"
#include "requests/PublicKeyRequest.h"
#include "requests/RegistrationRequest.h"
#include "requests/RequestHeader.h"
#include "responses/AesKeyResponse.h"
#include "responses/RegistrationResponse.h"
#include "protocol/ResponseCodes.h"
#include "requests/ReconnectRequest.h"

Client::Client(const std::string& transfer_file_path) : transfer(transfer_file_path), socket(io_context) {
    const PrivKeyFile priv_key_file(PrivKeyFile::PRIVATE_KEY_PATH);

    if (priv_key_file.does_file_exist()) {
        rsa_private = std::make_unique<RSAPrivateWrapper>(Base64Wrapper::decode(priv_key_file.load_private_key_file())); // client is already registered - use key in priv.key file
    } else {
        rsa_private = std::make_unique<RSAPrivateWrapper>(); // client is not registered yet, generate a new pair of keys
    }

    connect(); // client always attempts to connect to the server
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
    send_request(registration);

    // read the 7 byte response header, it declares how many payload bytes follow
    const ResponseHeader response_header = receive_response_header();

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
}

// PRIVATE AND PUBLIC KEY EXCHANGE HANDLER - sends the client public key and receives an encrypted aes key in return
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

    // send it on the same open connection
    send_request(public_key_request);

    // read the response to request 826
    const ResponseHeader response_header = receive_response_header();

    if (response_header.get_code() != RESPONSE_CODES::AES_KEY_SENT) {
        throw std::runtime_error("Server did not send an AES key");
    }

    // the payload size is validated inside AesKeyResponse
    const AesKeyResponse aes_key_response(receive_payload(response_header.get_payload_size()));

    // decrypt the AES key with the private RSA key that generated the public one (the aes key was encrypted at the server and can only be decrypted by the private key that was generated earlier at the client)
    std::vector<uint8_t> encrypted = aes_key_response.get_encrypted_aes_key();
    aes_key = rsa_private->decrypt(std::string(encrypted.begin(), encrypted.end()));

    // get the private key from the generated rsa key and encode it in base 64 (according to the project's specifications)
    const std::string encoded_private_key = Base64Wrapper::encode(rsa_private->getPrivateKey());

    // add client name, client id and private key to me.info
    const MeInfo me_info(MeInfo::ME_INFO_PATH, transfer.get_client_name(), client_id, encoded_private_key);
    me_info.save_me_info();

    // Create a new priv.key file and insert the private key inside it
    const PrivKeyFile priv_key_file(PrivKeyFile::PRIVATE_KEY_PATH);
    priv_key_file.save_private_key_file(encoded_private_key);
}

void Client::reconnect() {
    MeInfo me_info(MeInfo::ME_INFO_PATH);
    me_info.load_me_info();

    client_id = me_info.get_client_id();
    const ReconnectRequest reconnect_request(me_info.get_client_name());
    send_request(reconnect_request);

    const ResponseHeader response_header = receive_response_header();

    if (response_header.get_code() != RESPONSE_CODES::RECONNECT_SUCCESS) {
        throw std::runtime_error("Reconnection request was refused by the server");
    }

    // responses 1602, 1605 have the same payload structure
    const AesKeyResponse aes_key_response(receive_payload(response_header.get_payload_size()));

    const std::vector<uint8_t> encrypted = aes_key_response.get_encrypted_aes_key();
    aes_key = rsa_private->decrypt(std::string(encrypted.begin(), encrypted.end()));
}



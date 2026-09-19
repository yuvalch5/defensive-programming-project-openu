#include <boost/asio.hpp>
#include <iostream>

#include "crypto/AESWrapper.h"
#include "crypto/Base64Wrapper.h"
#include "crypto/RSAWrapper.h"
#include "protocol/Bytes.h"
#include "requests/RequestHeader.h"
#include "requests/RegistrationRequest.h"
#include "responses/RegistrationResponse.h"
#include "responses/ResponseHeader.h"
#include "transfer/Transfer.h"
#include "me-info//MeInfo.h"
#include "requests/PublicKeyRequest.h"
#include "responses/AesKeyResponse.h"
#include <algorithm>

// Using boost client connecting to server example from page 107 in the study guide
int main() {
    try {
        // read the server address, port and client name from the configuration file
        Transfer transfer("transfer.json");

        // a client registers only once - if me.info exists it is already known to the server
        if (MeInfo::does_me_info_exist(MeInfo::ME_INFO_PATH)) {
            std::cout << "Client is already registered, reconnect request is not implemented yet" << std::endl;
            return 0;
        }

        const std::string address = transfer.get_server_ip();
        const std::string port = std::to_string(transfer.get_server_port());

        // set up the connection objects
        boost::asio::io_context io_context;
        boost::asio::ip::tcp::socket my_socket(io_context);
        boost::asio::ip::tcp::resolver resolver(io_context);

        // build the registration request - the client id is zeroed, the server ignores it on code 825
        std::array<uint8_t, CLIENT_ID_BYTES> client_id{};
        RegistrationRequest registration(transfer.get_client_name());
        RequestHeader header(client_id, registration.get_code(), registration.get_payload_size());

        // join the header and the payload into a single buffer of 278 bytes
        std::vector<uint8_t> request = header.pack_header();
        std::vector<uint8_t> payload = registration.pack_payload();
        request.insert(request.end(), payload.begin(), payload.end());

        std::cout << "size: " << request.size() << std::endl;
        std::cout << bytes::convert_bytes_to_hex(request) << std::endl;

        // connect to the server
        boost::asio::connect(my_socket, resolver.resolve(address, port));

        std::cout << "Connected to " << address << ":" << port << std::endl;

        // send the request
        boost::asio::write(my_socket, boost::asio::buffer(request));

        // read the 7 byte response header, it declares how many payload bytes follow
        std::vector<uint8_t> response_header_bytes(ResponseHeader::RESPONSE_HEADER_BYTES);
        boost::asio::read(my_socket, boost::asio::buffer(response_header_bytes));

        ResponseHeader response_header(response_header_bytes);

        std::cout << "version: " << (int)response_header.get_version()
                  << " code: " << response_header.get_code()
                  << " payload size: " << response_header.get_payload_size() << std::endl;

        // registration succeeded - read the new client id and store the client identity
        if (response_header.get_code() == 1600) {
            // Defend the program - check that the payload size is not too large or too small before handling it
            if (response_header.get_payload_size() != CLIENT_ID_BYTES) {
                throw std::invalid_argument("Invalid registration response payload size");
            }

            std::vector<uint8_t> response_payload(response_header.get_payload_size());
            boost::asio::read(my_socket, boost::asio::buffer(response_payload));

            RegistrationResponse registration_response(response_payload);
            std::array<uint8_t, CLIENT_ID_BYTES> new_client_id = registration_response.get_client_id();

            std::cout << "client id: "
                      << bytes::convert_bytes_to_hex(
                             std::vector<uint8_t>(new_client_id.begin(), new_client_id.end()))
                      << std::endl;

            // Generate private key for client
            RSAPrivateWrapper rsa_private;
            std::string private_key = Base64Wrapper::encode(rsa_private.getPrivateKey());

            // add client name, client id and private key to me.info
            MeInfo me_info(transfer.get_client_name(), new_client_id, private_key);
            me_info.save_me_info(MeInfo::ME_INFO_PATH);

            // get the public key
            std::string public_key_string = rsa_private.getPublicKey();

            // check that the string is the same size as the expected public key bytes
            if (public_key_string.size() != PublicKeyRequest::PUBLIC_KEY_BYTES) {
                throw std::runtime_error("Unexpected public key size");
            }

            // copy the generated public key string to the public key array
            std::array<uint8_t, PublicKeyRequest::PUBLIC_KEY_BYTES> public_key{};
            std::copy(public_key_string.begin(), public_key_string.end(), public_key.begin());

            // build request 826
            PublicKeyRequest public_key_request(transfer.get_client_name(), public_key);
            RequestHeader public_key_header(new_client_id, public_key_request.get_code(), public_key_request.get_payload_size());

            // join the header and the payload into a single buffer of 438 bytes
            std::vector<uint8_t> key_packed_message = public_key_header.pack_header();
            std::vector<uint8_t> key_packed_payload = public_key_request.pack_payload();
            key_packed_message.insert(key_packed_message.end(), key_packed_payload.begin(), key_packed_payload.end()); // append the payload to the header

            // send it on the same open connection
            boost::asio::write(my_socket, boost::asio::buffer(key_packed_message));

            // read the response to request 826
            std::vector<uint8_t> aes_header_bytes(ResponseHeader::RESPONSE_HEADER_BYTES);
            boost::asio::read(my_socket, boost::asio::buffer(aes_header_bytes));
            ResponseHeader aes_response_header(aes_header_bytes);

            if (aes_response_header.get_code() != 1602) {
                throw std::runtime_error("Server did not send an AES key");
            }

            // the payload size is validated inside AesKeyResponse
            std::vector<uint8_t> aes_payload(aes_response_header.get_payload_size());
            boost::asio::read(my_socket, boost::asio::buffer(aes_payload));

            AesKeyResponse aes_key_response(aes_payload);

            // decrypt the AES key with the private RSA key that generated the public one
            std::vector<uint8_t> encrypted = aes_key_response.get_encrypted_aes_key();
            std::string aes_key = rsa_private.decrypt(std::string(encrypted.begin(), encrypted.end()));

            std::cout << "aes key size: " << aes_key.size() << std::endl;
            std::cout << "aes key: " << bytes::convert_bytes_to_hex(std::vector<uint8_t>(aes_key.begin(), aes_key.end())) << std::endl;
        }

        my_socket.close();
    }
    catch (const std::exception& error) {
        std::cerr << "Exception: " << error.what() << std::endl;
        return 1;
    }

    return 0;
}

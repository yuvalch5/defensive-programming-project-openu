#ifndef CLIENT_CLIENT_H
#define CLIENT_CLIENT_H
#include <boost/asio/io_context.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <memory>

#include "crypto/RSAWrapper.h"
#include "protocol/Bytes.h"
#include "responses/ResponseHeader.h"
#include "transfer/Transfer.h"

class Request;

// a class dedicated to represent a client in the app
class Client {
private:
    static constexpr uint32_t CHUNK_BYTES_SIZE = 4096; // every files is sent in blocks of 4096 bytes. AES block is 16 bytes, so chunk contains 256 blocks of data encrypted by AES
    static constexpr uint32_t MAX_PAYLOAD_BYTES = 1024; // protect the client from reading/handling/receiving an extremely large payload size (trying to prevent a DDoS attack for example)
    static constexpr uint32_t MAX_TOTAL_PACKETS_AMOUNT = 65535; // total packets are represented by 2 bytes, the largest number that can be represented by it is 65535
    static constexpr uint32_t MAX_FILE_BYTES = MAX_TOTAL_PACKETS_AMOUNT * CHUNK_BYTES_SIZE; // the max file size that can be sent is equal to the largest possible total packets value multiplied by the size of the chunks sent in each packet
    static constexpr uint32_t MAX_SEND_ATTEMPTS = 4; // attempting to send the file up to 4 times. The 4th failure end with request 902
    static constexpr uint32_t MAX_REQUEST_ATTEMPTS = 3; // attempting to resend a request after a failure up to 3 times
    Transfer transfer;
    boost::asio::io_context io_context;
    boost::asio::ip::tcp::socket socket;
    std::array<uint8_t, CLIENT_ID_BYTES> client_id{};
    std::unique_ptr<RSAPrivateWrapper> rsa_private; // use a pointer so the client can allocate a new key if they are not registered yet, or reuse an existing key in priv.key if they are already registered
    std::string aes_key;
    void connect();
    void send_request(const Request& request);
    ResponseHeader receive_response_header();
    std::vector<uint8_t> receive_payload(uint32_t payload_size);
    void send_file_packets(const std::string& file_content, uint32_t original_size, uint32_t content_size, uint32_t total_packets, const std::string& file_name);
    bool report_crc_result(const std::string& file_name, uint32_t client_crc, uint32_t server_crc, uint32_t attempt);

public:
    Client(const std::string& transfer_path);
    void register_client();
    void exchange_keys();
    bool reconnect();
    void send_file(const std::string& file_path);
    ResponseHeader send_request_and_get_header(const Request& request);
    std::vector<std::string> get_file_paths() const;
};

#endif //CLIENT_CLIENT_H

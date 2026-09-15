#include <boost/asio.hpp>
#include <iostream>
#include "requests/RequestHeader.h"
#include "requests/RegistrationRequest.h"
#include "responses/RegistrationResponse.h"
#include "responses/ResponseHeader.h"

void print_hex(const std::vector<uint8_t>& data) {
    for (uint8_t byte : data) {
        std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)byte;
    }
    std::cout << std::dec << std::endl;
}

// Using boost client connecting to server example from page 107 in the study guide
int main() {
    try {
        const char address[] = "127.0.0.1";
        const char port[] = "5555";

        boost::asio::io_context io_context;
        boost::asio::ip::tcp::socket s(io_context);
        boost::asio::ip::tcp::resolver resolver(io_context);

        std::array<uint8_t, 16> client_id{};
        RequestHeader header(client_id, 825, 255);
        RegistrationRequest registration("Michael Jackson");

        std::vector<uint8_t> request = header.pack_header();
        std::vector<uint8_t> payload = registration.pack_payload();
        request.insert(request.end(), payload.begin(), payload.end());

        std::cout << "size: " << request.size() << std::endl;
        print_hex(request);

        boost::asio::connect(s, resolver.resolve(address, port));

        std::cout << "Connected to " << address << ":" << port << std::endl;

        boost::asio::write(s, boost::asio::buffer(request));

        std::vector<uint8_t> response_header_bytes(7);
        boost::asio::read(s, boost::asio::buffer(response_header_bytes));

        ResponseHeader response_header(response_header_bytes);

        std::cout << "version: " << (int)response_header.get_version()
                  << " code: " << response_header.get_code()
                  << " payload size: " << response_header.get_payload_size() << std::endl;

        if (response_header.get_payload_size() > 0) {
            std::vector<uint8_t> response_payload(response_header.get_payload_size());
            boost::asio::read(s, boost::asio::buffer(response_payload));

            RegistrationResponse registration_response(response_payload);
            std::array<uint8_t, 16> new_client_id = registration_response.get_client_id();

            std::cout << "client id: ";
            print_hex(std::vector<uint8_t>(new_client_id.begin(), new_client_id.end()));
        }

        s.close();
    }
    catch (const std::exception& error) {
        std::cerr << "Exception: " << error.what() << std::endl;
        return 1;
    }

    return 0;
}

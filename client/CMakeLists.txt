cmake_minimum_required(VERSION 3.20)
project(client CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(BOOST_ROOT "C:/boost/boost_1_92_0/boost_1_92_0")

add_executable(client
        main.cpp
        requests/RegistrationRequest.cpp
        requests/RegistrationRequest.h
        requests/RequestHeader.cpp
        requests/RequestHeader.h
        responses/ResponseHeader.cpp
        responses/ResponseHeader.h
        protocol/Bytes.cpp
        protocol/Bytes.h
        responses/RegistrationResponse.cpp
        responses/RegistrationResponse.h
        transfer/Transfer.cpp
        transfer/Transfer.h
        protocol/Validation.cpp
        protocol/Validation.h
        file-management/MeInfo.cpp
        file-management/MeInfo.h
        crypto/AESWrapper.cpp
        crypto/AESWrapper.h
        crypto/RSAWrapper.cpp
        crypto/RSAWrapper.h
        crypto/Base64Wrapper.cpp
        crypto/Base64Wrapper.h
        requests/Request.cpp
        requests/Request.h
        requests/PublicKeyRequest.cpp
        requests/PublicKeyRequest.h
        responses/AesKeyResponse.cpp
        responses/AesKeyResponse.h
        Client.cpp
        Client.h
        protocol/ResponseCodes.h
        file-management/ClientFile.cpp
        file-management/ClientFile.h
        file-management/PrivKeyFile.cpp
        file-management/PrivKeyFile.h
        requests/ReconnectRequest.cpp
        requests/ReconnectRequest.h
        crypto/AESChunkEncryptor.cpp
        crypto/AESChunkEncryptor.h
        requests/SendFileRequest.cpp
        requests/SendFileRequest.h
        responses/FileReceivedResponse.cpp
        responses/FileReceivedResponse.h
        checksum/cksum.cpp
        checksum/cksum.h
        requests/CrcRequest.cpp
        requests/CrcRequest.h
        responses/ReceivedMessageResponse.cpp
        responses/ReceivedMessageResponse.h
        file-management/FilePath.cpp
        file-management/FilePath.h
)
set(CRYPTOPP_ROOT "C:/cryptopp")

target_include_directories(client PRIVATE ${CRYPTOPP_ROOT})
target_link_libraries(client PRIVATE ${CRYPTOPP_ROOT}/x64/Output/$<CONFIG>/cryptlib.lib)

set_property(TARGET client PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
configure_file(transfer.json ${CMAKE_CURRENT_BINARY_DIR}/transfer.json COPYONLY)

target_include_directories(client PRIVATE ${BOOST_ROOT})
target_compile_definitions(client PRIVATE _WIN32_WINNT=0x0A00)
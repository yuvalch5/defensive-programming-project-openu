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
        me-info/MeInfo.cpp
        me-info/MeInfo.h
)
configure_file(transfer.json ${CMAKE_CURRENT_BINARY_DIR}/transfer.json COPYONLY)

target_include_directories(client PRIVATE ${BOOST_ROOT})
target_compile_definitions(client PRIVATE _WIN32_WINNT=0x0A00)
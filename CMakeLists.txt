cmake_minimum_required(VERSION 3.16)
project(idb LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenSSL REQUIRED)

add_executable(idb
        shell/main.cpp
        shell/parser/parser.cpp
        shell/shcmds/shcmds.cpp
        server/server.cpp
)

target_link_libraries(idb PRIVATE OpenSSL::Crypto)

install(TARGETS idb DESTINATION bin)

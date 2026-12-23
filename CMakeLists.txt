cmake_minimum_required(VERSION 3.16)
project(idb LANGUAGES CXX)

# Enable C++17 (required for std::optional, std::any, std::filesystem)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Build the 'idb' executable from all three source files
add_executable(idb
        shell/main.cpp
        shell/parser/parser.cpp
        shell/shcmds/shcmds.cpp
)

install(TARGETS idb DESTINATION bin)

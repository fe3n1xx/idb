/*
 * app/main.cpp
 * Main file for the terminal idb
 * syntax:
 * version: idb -v
 * idb [-s/-c] <based>:
 * idb -s <file.idbsh> // runs idb shell idbsh fille
 * idb -c [INSTRUCTION] // runs idb shell command
 */
#include <iostream>
#include <string>
#include <string_view>

int main(int argc, char *argv[])
{
    // read argv[1] -s/-c
    if (argc > 1 && std::string_view(argv[1]) == "-s")
    {
        // Run shell file
    }
    else if (argc > 1 && std::string_view(argv[1]) == "-c")
    {
        // Run command
    }
    else if (argc > 1 && std::string_view(argv[1]) == "-v")
    {
        std::cout << "IDB DATABASE\nv0.0dev" << std::endl;
        exit(0);
    }
}
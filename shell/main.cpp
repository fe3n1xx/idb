/*
* app/main.cpp
 * Main file for the terminal idb
 * syntax:
 * version: idb -v
 * idb [-s/-c] <based>:
 * idb -s <file.idbsh> // runs idb shell idbsh fille
 * idb -c [INSTRUCTION] // runs idb shell command
 *
 * while using -c use single quotes
 */
#include <filesystem>
#include <iostream>
#include <string>
#include <string_view>
#include "parser/parser.hpp"
#include "shcmds/shcmds.hpp"
#include <fstream>

std::string banner =
    "                              \n"
    "    \033[0;1;34;94m██\033[0m           \033[0;34m▄▄\033[0m  \033[0;34m▄▄\033[0m       \n"
    "    \033[0;34m▀▀\033[0m           \033[0;37m██\033[0m  \033[0;37m██\033[0m       \n"
    "  \033[0;34m████\033[0m      \033[0;37m▄███▄██\033[0m  \033[0;37m██▄\033[0;1;30;90m███▄\033[0m  \n"
    "    \033[0;37m██\033[0m     \033[0;37m██▀\033[0m  \033[0;1;30;90m▀██\033[0m  \033[0;1;30;90m██▀\033[0m  \033[0;1;30;90m▀██\033[0m \n"
    "    \033[0;37m██\033[0m     \033[0;1;30;90m██\033[0m    \033[0;1;30;90m██\033[0m  \033[0;1;30;90m██\033[0m    \033[0;1;34;94m██\033[0m \n"
    " \033[0;1;30;90m▄▄▄██▄▄▄\033[0m  \033[0;1;30;90m▀██▄▄\033[0;1;34;94m███\033[0m  \033[0;1;34;94m███▄▄██▀\033[0m \n"
    " \033[0;1;30;90m▀▀▀▀▀▀▀\033[0;1;34;94m▀\033[0m    \033[0;1;34;94m▀▀▀\033[0m \033[0;1;34;94m▀▀\033[0m  \033[0;1;34;94m▀▀\033[0m \033[0;34m▀▀▀\033[0m\n";

// helper for -c
void createAndAppend(const std::string& path, const std::string& line) {
    std::ofstream file(path, std::ios::app);
    if (!file.is_open()) {
        std::cerr << "Error opening " << path << "\n";
        return;
    }

    bool inQuotes = false;
    for (char c : line) {
        if (c == '"') {
            inQuotes = !inQuotes;
        }
        file << c;
        // Start a new line after every semicolon outside of quotes
        if (c == ';' && !inQuotes) {
            file << "\n";
        }
    }
    file << "\n";
}

// main
int main(int argc, char *argv[])
{
    // read argv[1] -s/-c
    // -s
    if (argc >= 3 && std::string_view(argv[1]) == "-s")
    {
        std::cout << banner;
        // run idbsh
        parse(argv[2]);
        return 0;
    }
    // -c
    else if (argc >= 3 && std::string_view(argv[1]) == "-c")
    {
        // run command
        std::cout << banner;
        std::string tfl = "/tmp/temp.idbsh";
        std::string rest;

        // loop through everything from argv[2] to the end
        for (int i = 2; i < argc; ++i) {
            if (i > 2) {
                rest += " "; // Add a space between arguments
            }
            rest += argv[i];
        }

        // make temp .idbsh file
        createAndAppend(tfl, rest);
        // run temp .idbsh file
        parse(tfl);
        // delete temp .idbsh file
        if (!std::filesystem::remove(tfl))
        {
            std::cerr << "Error removing temporary database: " << tfl << "\n";
        }
    }
    else if (argc > 1 && std::string_view(argv[1]) == "-v")
    {
        std::cout << banner << "IDB DATABASE\nv0.1" << std::endl;

        exit(0);
    }
}
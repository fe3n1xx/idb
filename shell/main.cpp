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
#include "../server/server.hpp"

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
        std::cout << parse(argv[2]);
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
        std::cout << parse(tfl);
        // delete temp .idbsh file
        if (!std::filesystem::remove(tfl))
        {
            std::cerr << "Error removing temporary database: " << tfl << "\n";
        }
    }
    else if (argc > 1 && std::string_view(argv[1]) == "-v")
    {
        std::cout << banner << "IDB DATABASE\nv0.2dev" << std::endl;

        exit(0);
    }
    // -n <db> <password> [log] [port]
    else if (argc >= 4 && std::string_view(argv[1]) == "-n")
    {
        std::cout << banner;
        std::string dbPath = argv[2];
        std::string password = argv[3];

        bool log = true;
        if (argc >= 5)
        {
            std::string_view logArg(argv[4]);
            log = (logArg == "true" || logArg == "1");
        }

        int port = 6380;
        if (argc >= 6)
        {
            try
            {
                port = std::stoi(argv[5]);
            }
            catch (...)
            {
                std::cerr << "Error: Invalid port '" << argv[5] << "'\n";
                return 1;
            }
        }

        startServer(port, dbPath, password, log);
        return 0;
    }

    // -r <ip[:port]> [-s <file.idbsh> | <request>]
    else if (argc >= 4 && std::string_view(argv[1]) == "-r")
    {
        std::cout << banner;
        std::string target = argv[2];
        std::string host = target;
        int port = 6380; // Default port if none specified

        size_t colonPos = target.find(':');
        if (colonPos != std::string::npos)
        {
            host = target.substr(0, colonPos);
            try
            {
                port = std::stoi(target.substr(colonPos + 1));
            }
            catch (...)
            {
                std::cerr << "Error: Invalid port in '" << target << "'\n";
                return 1;
            }
        }

        std::string req;

        // Mode 1: Run a local .idbsh script file remotely (-s <file.idbsh>)
        if (std::string_view(argv[3]) == "-s")
        {
            if (argc < 5)
            {
                std::cerr << "Error: Missing script file path after -s\n";
                return 1;
            }

            std::ifstream scriptFile(argv[4]);
            if (!scriptFile.is_open())
            {
                std::cerr << "Error opening script file: " << argv[4] << "\n";
                return 1;
            }

            // Read entire .idbsh file into 'req'
            std::ostringstream ss;
            ss << scriptFile.rdbuf();
            req = ss.str();
        }
        // Mode 2: Run inline command(s)
        else
        {
            for (int i = 3; i < argc; ++i)
            {
                if (i > 3) req += " ";
                req += argv[i];
            }
        }

        std::cout << request(host, port, req);
        return 0;
    }


}
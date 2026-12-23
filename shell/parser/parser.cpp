//
// Created by nm on 22/12/2026.
//

#include "parser.hpp"
#include <optional>
#include <fstream>
#include "../shcmds/shcmds.hpp"
#include <any>
#include <iostream>
#include <string>
#include <bits/locale_facets_nonio.h>
#include <sstream>

std::string db(std::string line)
{
    // 1. Remove starting whitespace
    size_t firstChar = line.find_first_not_of(" \t");
    if (firstChar == std::string::npos) {
        return "";
    }
    line.erase(0, firstChar);

    // 2. Remove "db " (3 characters)
    if (line.rfind("db ", 0) == 0) {
        line.erase(0, 3);
    }

    // 3. Remove ';' and anything after it (like comments)
    size_t final = line.find_first_of(";");
    if (final != std::string::npos) {
        line.erase(final); // Erases from ';' to the end of the string
    }

    return line;
}
void add(std::string f, std::string type, std::string name, std::string value)
{
    //
    writeValue(type, f, name, value);
    return;
}
void set(std::string f, std::string type, std::string name, std::string value)
{
    //
    setValue(type, f, name, value);
    return;
}
void del(std::string f, std::string name)
{
    //
    idbshDelete(f, name);
}
std::any read(std::string f, std::string type, std::string name)
{
    if (type == "s") {
        return readSValue(f, name);
    } else if (type == "i") {
        return readIValue(f, name).value_or(-1);
    } else if (type == "b") {
        return readBValue(f, name).value_or(false);
    } else if (type == "f") {
        return readFValue(f, name).value_or(0.0f);
    } else {
        return {};
    }
}

std::string remPfxAndSC(std::string str)
{
    // remove prefix
    if (str.rfind("add ", 0) == 0)
    {
        str.erase(0, 4);
    }
    else if (str.rfind("set ", 0) == 0)
    {
        str.erase(0, 4);
    }
    else if (str.rfind("del ", 0) == 0)
    {
        str.erase(0, 4);
    }
    else if (str.rfind("read ", 0) == 0)
    {
        str.erase(0, 5);
    }
    else if (str.rfind("db ", 0) == 0)
    {
        str.erase(0, 3);
    }
    // remove ; (SC)
    size_t semi = str.find_first_of(";");
    if (semi != std::string::npos)
    {
        str.erase(semi);
    }
    return str;
}

/*
 * PARSER
 */

void parse(std::string sh)
{
    std::ifstream file(sh);
    if (!file.is_open())
    {
        std::cerr << "Error opening file " << sh << std::endl;
        return;
    }

    std::string f = "";
    std::string line;

    std::string type;
    std::string name;
    std::string value;

    while (std::getline(file, line))
    {
        // Strip leading space
        size_t firstChar = line.find_first_not_of(" \t");
        if (firstChar == std::string::npos) {
            continue; // Skip empty lines
        }
        line.erase(0, firstChar);

        // Skip comment lines
        if (line.rfind("//", 0) == 0) {
            continue;
        }
        // Route the command
        if (line.rfind("db ", 0) == 0) {
            f = db(line);
        } else if (line.rfind("exit", 0) == 0) {
            break;

        } else if (f.empty()) {
            std::cerr << "Error: No database selected.\n";
            continue;
        } else if (line.rfind("add ", 0) == 0) {
            // add s hello "woo har";
            line = remPfxAndSC(line);
            std::istringstream stream(line);
            stream >> type >> name;
            std::getline(stream >> std::ws, value);
            add(f, type, name, value);
        } else if (line.rfind("set ", 0) == 0) {
            // set s hello "nmt";
            line = remPfxAndSC(line);
            std::istringstream stream(line);
            stream >> type >> name;
            std::getline(stream >> std::ws, value);
            set(f, type, name, value);
        } else if (line.rfind("del ", 0) == 0) {
            // del hello;
            line = remPfxAndSC(line);
            std::istringstream stream(line);
            idbshDelete(f, line);
        } else if (line.rfind("read ", 0) == 0) {
            // read s hello;
            line = remPfxAndSC(line);
            std::istringstream stream(line);
            stream >> type >> name;

            std::any val = read(f, type, name);
            if (!val.has_value()) {
                std::cout << "null\n";
            } else if (type == "s") {
                std::cout << std::any_cast<std::string>(val) << "\n";
            } else if (type == "i") {
                std::cout << std::any_cast<int>(val) << "\n";
            } else if (type == "b") {
                std::cout << (std::any_cast<bool>(val) ? "true" : "false") << "\n";
            } else if (type == "f") {
                std::cout << std::any_cast<float>(val) << "\n";
            }
        }
    }
}


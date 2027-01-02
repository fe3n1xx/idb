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
#include <openssl/sha.h>
#include <iomanip>

std::string sha256(const std::string& input)
{
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256(reinterpret_cast<const unsigned char*>(input.c_str()), input.size(), hash);

    std::ostringstream out;
    for (unsigned char c : hash)
    {
        out << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(c);
    }
    return out.str();
}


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
    } else if (str.rfind("findv ", 0) == 0)
    {
        str.erase(0, 6);
    }
    else if (str.rfind("findn ", 0) == 0)
    {
        str.erase(0, 6);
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

std::string parse(std::string sh, std::string lockedDb, std::string requiredPassHash)
{
    std::ifstream file(sh);
    if (!file.is_open())
    {
        return "Error opening file " + sh + "\n";
    }

    std::ostringstream out; // Collects all output across the whole script
    std::string f = lockedDb;
    bool isNetwork = !lockedDb.empty();
    bool isAuthed = !isNetwork || requiredPassHash.empty(); // Local mode is always authed
    std::string line;

    while (std::getline(file, line))
    {
        std::string type;
        std::string name;
        std::string value;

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
            if (isNetwork) {
                return "Error: Changing database is forbidden over network.\n";
            }
            f = db(line);
        } else if (line.rfind("auth ", 0) == 0) {
            std::string pass = line.substr(5);
            size_t semi = pass.find(';');
            if (semi != std::string::npos) pass.erase(semi);

            size_t s = pass.find_first_not_of(" \t");
            size_t e = pass.find_last_not_of(" \t");
            pass = (s == std::string::npos) ? "" : pass.substr(s, e - s + 1);

            if (sha256(pass) == requiredPassHash) {
                isAuthed = true;
            } else {
                return "Error: Invalid password.\n";
            }
        } else if (line.rfind("exit", 0) == 0) {
            break;
        } else if (f.empty()) {
            out << "Error: No database selected.\n";
            continue;
        } else if (line.rfind("add ", 0) == 0) {
            if (!isAuthed) return "Error: Authentication required for 'add'.\n";
            line = remPfxAndSC(line);
            std::istringstream stream(line);
            stream >> type;
            if (type == "a") {
                std::string elemType;
                stream >> elemType >> name;
                std::getline(stream >> std::ws, value);
                writeAValue(f, elemType, name, value);
            } else {
                stream >> name;
                std::getline(stream >> std::ws, value);
                add(f, type, name, value);
            }
        } else if (line.rfind("set ", 0) == 0) {
            if (!isAuthed) return "Error: Authentication required for 'set'.\n";
            line = remPfxAndSC(line);
            std::istringstream stream(line);
            stream >> type;
            if (type == "a") {
                std::string elemType;
                stream >> elemType >> name;
                std::getline(stream >> std::ws, value);
                setAValue(f, elemType, name, value);
            } else {
                stream >> name;
                std::getline(stream >> std::ws, value);
                set(f, type, name, value);
            }
        } else if (line.rfind("del ", 0) == 0) {
            if (!isAuthed) return "Error: Authentication required for 'del'.\n";
            line = remPfxAndSC(line);
            std::istringstream stream(line);
            stream >> name;
            idbshDelete(f, name);
        } else if (line.rfind("read ", 0) == 0) {
            line = remPfxAndSC(line);
            std::istringstream stream(line);
            stream >> type;
            if (type == "a") {
                std::string elemType;
                stream >> elemType >> name;
                out << readAValue(f, elemType, name) << "\n";
            } else {
                stream >> name;

                std::any val = read(f, type, name);
                if (!val.has_value()) {
                    out << "null\n";
                } else if (type == "s") {
                    out << std::any_cast<std::string>(val) << "\n";
                } else if (type == "i") {
                    out << std::any_cast<int>(val) << "\n";
                } else if (type == "b") {
                    out << (std::any_cast<bool>(val) ? "true" : "false") << "\n";
                } else if (type == "f") {
                    out << std::any_cast<float>(val) << "\n";
                }
            }
        } else if (line.rfind("findv ", 0) == 0) {
            line = remPfxAndSC(line);
            std::istringstream stream(line);
            std::getline(stream >> std::ws, value);
            out << findv(f, value);
        } else if (line.rfind("findn ", 0) == 0) {
            line = remPfxAndSC(line);
            std::istringstream stream(line);
            stream >> name;
            out << findn(f, name);
        }
    }

    return out.str();
}

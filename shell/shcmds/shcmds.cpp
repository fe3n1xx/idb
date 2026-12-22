//
// Created by nm on 22/12/2026.
//

#include <optional>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "shcmds.hpp"


std::string readSValue(std::string fileW, std::string name)
{
    // open file
    std::ifstream file(fileW);
    if (!file.is_open())
    {
        std::cerr << "Error opening file " << fileW << "\n";
        return "null";
    }

    std::string target = "s " + name + " ";
    std::string line;

    while (std::getline(file, line))
    {
        if (line.rfind(target, 0) == 0)
        {
            line.erase(0, target.length());
            if (line.size() >= 2 && line.front() == '"' && line.back() == '"')
            {
                line.erase(0, 1); // Remove first quote
                line.pop_back();  // Remove last quote
            }
            return line;

        }
    }
    return "null";
}

std::optional<int> readIValue(std::string fileW, std::string name)
{
    // open file
    std::ifstream file(fileW);
    if (!file.is_open())
    {
        std::cerr << "Error opening file " << fileW << "\n";
        return std::nullopt;
    }

    std::string target = "i " + name + " ";
    std::string line;

    while (std::getline(file, line))
    {
        if (line.rfind(target, 0) == 0)
        {
            line.erase(0, target.length());
            int tor = std::stoi(line);
            return tor;
        }
    }
    return std::nullopt;
}
std::optional<bool> readBValue(std::string fileW, std::string name)
{
    // open file
    std::ifstream file(fileW);
    if (!file.is_open())
    {
        std::cerr << "Error opening file " << fileW << "\n";
        return std::nullopt;
    }

    std::string target = "b " + name + " ";
    std::string line;

    while (std::getline(file, line))
    {
        if (line.rfind(target, 0) == 0)
        {
            line.erase(0, target.length());
            bool tor = (line == "true" || line == "1");
            return tor;
        }
    }
    return std::nullopt;
}
std::optional<float> readFValue(std::string fileW, std::string name)
{
    //
    // open file
    std::ifstream file(fileW);
    if (!file.is_open())
    {
        std::cerr << "Error opening file " << fileW << "\n";
        return std::nullopt;
    }

    std::string target = "f " + name + " ";
    std::string line;

    while (std::getline(file, line))
    {
        if (line.rfind(target, 0) == 0)
        {
            line.erase(0, target.length());
            float tor = std::stof(line);
            return tor;
        }
    }
    return std::nullopt;
}

void writeValue(std::string type, std::string fileW, std::string name, std::string value)
{
    if (type != "s" && type != "i" && type != "b" && type != "f")
    {
        return;
    }
    // open file
    std::ofstream file(fileW, std::ios::app);
    if (!file.is_open())
    {
        std::cerr << "Error opening file " << fileW << "\n";
        return;
    }

    if (type == "s")
    {
        if (!(value.size() >= 2 && value.front() == '"' && value.back() == '"'))
        {
            value = '"' + value + '"';
        }

        file << "s " + name + " " + value << "\n";
        return;
    } else if (type == "i")
    {
        // int
        file << "i " + name + " " + value << "\n";
        return;
    } else if (type == "b")
    {
        // bool
        file << "b " + name + " " + value << "\n";
        return;
    } else if (type == "f")
    {
        // float
        file << "f " + name + " " + value << "\n";
        return;
    } else return;
}

int main()
{
    // temp for testing
    std::string f = "/home/nm/Desktop/Coding/idb/app/db.idb"; // Adjust to where db.idb actually is
    std::cout << readSValue(f, "hello") << std::endl;
    std::cout << readIValue(f, "goodbye").value_or(-1) << std::endl;
    std::cout << readBValue(f, "goob").value_or(false) << std::endl;
    std::cout << readFValue(f, "fltpn").value_or(-1.0f) << std::endl;
    writeValue("s", f, "ain", "hello");
    std::cout << readSValue(f, "ain") << std::endl;
}
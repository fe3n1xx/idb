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

void idbshDelete(const std::string& fileW, const std::string& name)
{
    std::ifstream inFile(fileW);
    if (!inFile.is_open())
    {
        std::cerr << "Error opening file " << fileW << "\n";
        return;
    }

    std::vector<std::string> lines;
    std::string line;

    // 1. Read every line and keep only the ones that DON'T match the 2nd word
    while (std::getline(inFile, line))
    {
        std::istringstream stream(line);
        std::string type, key;

        // Extract 1st word (type) and 2nd word (key)
        if (stream >> type >> key && key == name)
        {
            continue; // Skip this line (effectively deleting it)
        }

        lines.push_back(line);
    }
    inFile.close();

    // 2. Reopen the file in overwrite mode (default) and write back the kept lines
    std::ofstream outFile(fileW);
    if (!outFile.is_open())
    {
        std::cerr << "Error writing to file " << fileW << "\n";
        return;
    }

    for (const std::string& keptLine : lines)
    {
        outFile << keptLine << "\n";
    }
}

void setValue(std::string type, std::string fileW, std::string name, std::string value)
{
    //
    if (type != "s" && type != "i" && type != "b" && type != "f") return;
    idbshDelete(fileW, name);
    writeValue(type, fileW, name, value);
    return;
}
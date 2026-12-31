//
// Created by nm on 22/12/2026.
//

#include <optional>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>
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

            try{
                int tor = std::stoi(line);
                return tor;
            }
            catch (const std::invalid_argument&){
                std::cerr << "Invalid integer value\n";
                return std::nullopt;
            }
            catch (const std::out_of_range&){
                std::cerr << "Integer value out of range\n";
                return std::nullopt;
            }
            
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

            try{
                float tor = std::stof(line);
                return tor;
            }
            catch (const std::invalid_argument&){
                std::cerr << "Invalid float value\n";
                return std::nullopt;
            }
            catch (const std::out_of_range&){
                std::cerr << "Float value out of range\n";
                return std::nullopt;
            }
            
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

    while (std::getline(inFile, line))
    {
        std::istringstream stream(line);
        std::string type, word2, word3;

        if (stream >> type >> word2)
        {
            if (type == "a" && stream >> word3 && word3 == name)
            {
                continue; // Skip matching array line (3rd word)
            }
            if (type != "a" && word2 == name)
            {
                continue; // Skip matching normal variable line (2nd word)
            }
        }

        lines.push_back(line);
    }
    inFile.close();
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
std::string findn(const std::string& fileW, const std::string& query)
{

    std::ifstream file(fileW);
    std::string result;

    if (!file.is_open())
    {
        std::cerr << "Error opening file " << fileW << "\n";
        return "";
    }

    std::string line;
    while (std::getline(file, line))
    {
        std::istringstream stream(line);
        std::string type, word2, word3;

        if (stream >> type >> word2)
        {
            if (type == "a" && stream >> word3)
            {
                if (word3.find(query) != std::string::npos)
                {
                    result += "a " + word2 + " " + word3 + "\n";
                }
            }
            else if (type != "a" && word2.find(query) != std::string::npos)
            {
                result += type + " " + word2 + "\n";
            }
        }
    }

    return result;

}
std::string findv(const std::string& fileW, std::string query)
{
    std::ifstream file(fileW);
    std::string result;

    if (!file.is_open())
    {
        std::cerr << "Error opening file " << fileW << "\n";
        return "";
    }

    // Strip outer quotes from the search query if present
    if (query.size() >= 2 && query.front() == '"' && query.back() == '"')
    {
        query.erase(0, 1);
        query.pop_back();
    }

    std::string line;
    while (std::getline(file, line))
    {
        std::istringstream stream(line);
        std::string type, name, val;

        if (stream >> type >> name && std::getline(stream >> std::ws, val))
        {
            // Strip outer quotes from stored string values
            if (val.size() >= 2 && val.front() == '"' && val.back() == '"')
            {
                val.erase(0, 1);
                val.pop_back();
            }

            if (val == query)
            {
                result += type + " " + name + "\n";
            }
        }
    }

    return result;
}

/*
 *
 * ARRAYS SECTION - FOR V0.2
 *
 */

// Helper 1: Trim leading/trailing spaces
static std::string trimSpaces(const std::string& s)
{
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

// Helper 2: Split "[a, b, c]" into a vector of strings (quote-aware)
static std::vector<std::string> parseArrayItems(const std::string& rawArray, bool stripQuotes)
{
    std::vector<std::string> items;
    size_t openB = rawArray.find('[');
    size_t closeB = rawArray.rfind(']');
    if (openB == std::string::npos || closeB == std::string::npos || closeB <= openB)
    {
        return items;
    }

    std::string inner = rawArray.substr(openB + 1, closeB - openB - 1);
    if (trimSpaces(inner).empty())
    {
        return items;
    }

    std::string current;
    bool inQuotes = false;

    for (char c : inner)
    {
        if (c == '"')
        {
            inQuotes = !inQuotes;
            current += c;
        }
        else if (c == ',' && !inQuotes)
        {
            std::string item = trimSpaces(current);
            if (stripQuotes && item.size() >= 2 && item.front() == '"' && item.back() == '"')
            {
                item.erase(0, 1);
                item.pop_back();
            }
            items.push_back(item);
            current.clear();
        }
        else
        {
            current += c;
        }
    }

    // Push the final element after the last comma
    std::string item = trimSpaces(current);
    if (stripQuotes && item.size() >= 2 && item.front() == '"' && item.back() == '"')
    {
        item.erase(0, 1);
        item.pop_back();
    }
    items.push_back(item);

    return items;
}

// Helper 3: Check if name has "[index]" (1-based). Returns true if indexed.
static bool extractIndex1Based(const std::string& rawName, std::string& baseName, int& zeroBasedIndex)
{
    size_t openB = rawName.find('[');
    size_t closeB = rawName.rfind(']');
    if (openB != std::string::npos && closeB != std::string::npos && closeB > openB + 1)
    {
        baseName = rawName.substr(0, openB);
        try
        {
            int idx1 = std::stoi(rawName.substr(openB + 1, closeB - openB - 1));
            zeroBasedIndex = idx1 - 1; // Convert 1-based to 0-based
            return true;
        }
        catch (...)
        {
            zeroBasedIndex = -1;
            return true;
        }
    }
    baseName = rawName;
    zeroBasedIndex = -1;
    return false;
}

std::string readAValue(const std::string& fileW, const std::string& elemType, const std::string& name)
{
    std::ifstream file(fileW);
    if (!file.is_open())
    {
        std::cerr << "Error opening file " << fileW << "\n";
        return "null";
    }

    std::string baseName;
    int idx = -1;
    bool isIndexed = extractIndex1Based(name, baseName, idx);

    std::string target = "a " + elemType + " " + baseName + " ";
    std::string line;

    while (std::getline(file, line))
    {
        if (line.rfind(target, 0) == 0)
        {
            line.erase(0, target.length());
            if (!isIndexed)
            {
                return line; // Return whole "[...]" array
            }

            std::vector<std::string> items = parseArrayItems(line, elemType == "s");
            if (idx >= 0 && idx < static_cast<int>(items.size()))
            {
                return items[idx];
            }
            return "null"; // Index out of bounds (< 1 or > size)
        }
    }
    return "null";
}

void writeAValue(const std::string& fileW, const std::string& elemType, const std::string& name, const std::string& value)
{
    if (elemType != "s" && elemType != "i" && elemType != "b" && elemType != "f")
    {
        return;
    }

    std::ofstream file(fileW, std::ios::app);
    if (!file.is_open())
    {
        std::cerr << "Error opening file " << fileW << "\n";
        return;
    }

    file << "a " << elemType << " " << name << " " << value << "\n";
}

void setAValue(const std::string& fileW, const std::string& elemType, const std::string& name, std::string value)
{
    std::string baseName;
    int idx = -1;
    bool isIndexed = extractIndex1Based(name, baseName, idx);

    // Case 1: Overwriting the whole array (e.g., set a i nums [4, 5, 6];)
    if (!isIndexed)
    {
        idbshDelete(fileW, baseName);
        writeAValue(fileW, elemType, baseName, value);
        return;
    }

    // Case 2: Updating a single 1-based index (e.g., set a s fruits[1] "pear";)
    std::string rawArray = readAValue(fileW, elemType, baseName);
    if (rawArray == "null")
    {
        return;
    }

    // Keep quotes on existing items so we can rebuild "[...]" cleanly
    std::vector<std::string> items = parseArrayItems(rawArray, false);
    if (idx < 0 || idx >= static_cast<int>(items.size()))
    {
        std::cerr << "Error: Array index out of bounds (1-based).\n";
        return;
    }

    if (elemType == "s" && !(value.size() >= 2 && value.front() == '"' && value.back() == '"'))
    {
        value = '"' + value + '"';
    }
    items[idx] = value;

    // Rebuild "[item1, item2, ...]"
    std::string rebuilt = "[";
    for (size_t i = 0; i < items.size(); ++i)
    {
        if (i > 0) rebuilt += ", ";
        rebuilt += items[i];
    }
    rebuilt += "]";

    idbshDelete(fileW, baseName);
    writeAValue(fileW, elemType, baseName, rebuilt);
}

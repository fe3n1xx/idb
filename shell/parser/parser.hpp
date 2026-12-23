//
// Created by nm on 22/12/2026.
//

#ifndef IDB_PARSER_HPP
#define IDB_PARSER_HPP

#include <string>
#include <optional>
#include <any>

struct Entry
{
    std::string type;
    std::string name;
    std::string value;
};

std::string db(std::string line);
void add(std::string f, std::string type, std::string name, std::string value);
void set(std::string f, std::string name, std::string value);
void del(std::string f, std::string name);
std::any read(std::string f, std::string type, std::string name);

void parse(std::string f);

#endif //IDB_PARSER_HPP
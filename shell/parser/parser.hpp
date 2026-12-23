//
// Created by nm on 22/12/2026.
//

#pragma once
#include <string>
#include <any>

std::string sha256(const std::string& input);
std::string db(std::string line);
void add(std::string f, std::string type, std::string name, std::string value);
void set(std::string f, std::string type, std::string name, std::string value);
void del(std::string f, std::string name);
std::any read(std::string f, std::string type, std::string name);
std::string remPfxAndSC(std::string str);
std::string parse(std::string sh, std::string lockedDb = "", std::string requiredPassHash = "");

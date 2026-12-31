//
// Created by nm on 22/12/2026.
//
#pragma once

#ifndef IDB_SHCMDS_HPP
#define IDB_SHCMDS_HPP

#include <optional>
#include <string>

std::string readSValue(std::string fileW, std::string name);
std::optional<int> readIValue(std::string fileW, std::string name);
std::optional<bool> readBValue(std::string fileW, std::string name);
std::optional<float> readFValue(std::string fileW, std::string name);
void writeValue(std::string type, std::string fileW, std::string name, std::string value);
void idbshDelete(const std::string& fileW, const std::string& name);
void setValue(std::string type, std::string fileW, std::string name, std::string value);
std::string findv(const std::string& fileW, std::string query);
std::string findn(const std::string& fileW, const std::string& query);
std::string readAValue(const std::string& fileW, const std::string& elemType, const std::string& name);
void writeAValue(const std::string& fileW, const std::string& elemType, const std::string& name, const std::string& value);
void setAValue(const std::string& fileW, const std::string& elemType, const std::string& name, std::string value);

#endif //IDB_SHCMDS_HPP
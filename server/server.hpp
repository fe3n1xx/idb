//
// Created by nm on 23/12/2026.
//

#ifndef IDB_SERVER_HPP
#define IDB_SERVER_HPP

#include <string>

int createSock(int port);
void startServer(int port, std::string dbPath, std::string password, bool log = true);
std::string request(const std::string& host, int port, const std::string& req);


#endif //IDB_SERVER_HPP
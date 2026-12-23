//
// Created by nm on 23/12/2026.
//
#include <iostream>
#include <fstream>
#include <filesystem>
#include <sys/socket.h>
#include <cstring>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <mutex>
#include <thread>
#include <netdb.h>
#include "../shell/parser/parser.hpp"
#include "../shell/shcmds/shcmds.hpp"

static std::mutex dbMutex;

// Helper: write script to temp file (splitting ';' outside quotes onto new lines)
static void writeNetScript(const std::string& path, const std::string& script)
{
    std::ofstream file(path, std::ios::trunc);
    if (!file.is_open()) return;

    bool inQuotes = false;
    for (char c : script)
    {
        if (c == '"') inQuotes = !inQuotes;
        file << c;
        if (c == ';' && !inQuotes) file << "\n";
    }
    file << "\n";
}

// Create socket & listen
int createSock(int port)
{
    int serverFd = socket(AF_INET, SOCK_STREAM, 0);
    if (serverFd < 0)
    {
        perror("Socket failed (sfd)");
        return -1;
    }

    int opt = 1;
    if (setsockopt(serverFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(int)) < 0)
    {
        perror("Socket failed (sso)");
        close(serverFd);
        return -1;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(port);

    if (bind(serverFd, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0)
    {
        perror("Bind failed (bnd)");
        close(serverFd);
        return -1;
    }

    if (listen(serverFd, SOMAXCONN) < 0)
    {
        perror("Listen failed (lst)");
        close(serverFd);
        return -1;
    }

    return serverFd;
}

// Handle a single connected client in its own thread
static void handleClient(int clientFd, std::string clientIp, int port, std::string dbPath, std::string passHash, bool log)
{
    char buffer[4096];
    ssize_t bytesRead = recv(clientFd, buffer, sizeof(buffer) - 1, 0);

    if (bytesRead <= 0)
    {
        if (bytesRead < 0) perror("recv failed");
        close(clientFd);
        return;
    }

    buffer[bytesRead] = '\0';
    std::string req(buffer);

    if (log)
    {
        std::cout << "IDB Server accepted connection on port " << port << "\n"
                  << "IP: " << clientIp << "\n"
                  << "Request: " << req << std::endl;
    }

    // Lock database access so concurrent requests don't corrupt the .idb file
    std::string response;
    {
        std::lock_guard<std::mutex> lock(dbMutex);
        std::string tmpScript = "/tmp/idb_net_" + std::to_string(clientFd) + ".idbsh";

        writeNetScript(tmpScript, req);
        response = parse(tmpScript, dbPath, passHash);
        std::filesystem::remove(tmpScript);
    }

    if (response.empty())
    {
        response = "OK\n";
    }

    send(clientFd, response.c_str(), response.size(), 0);
    close(clientFd);
}

// Start server around a specific database
void startServer(int port, std::string dbPath, std::string password, bool log)
{
    std::string passHash = password.empty() ? "" : sha256(password);
    password.clear(); // Wipe plaintext password from memory

    int serverFd = createSock(port);
    if (serverFd < 0)
    {
        std::cerr << "startServer(" << port << ") failed to create socket.\n";
        return;
    }
    std::cout << "IDB Server listening on port " << port << " for DB: " << dbPath << std::endl;

    while (true)
    {
        sockaddr_in clientAddr{};
        socklen_t clientAddrLen = sizeof(clientAddr);
        int clientFd = accept(serverFd, (struct sockaddr*)&clientAddr, &clientAddrLen);

        if (clientFd < 0)
        {
            perror("accept failed");
            continue;
        }

        std::string clientIp = inet_ntoa(clientAddr.sin_addr);
        std::thread(handleClient, clientFd, clientIp, port, dbPath, passHash, log).detach();
    }
}


std::string request(const std::string& ip, int port, const std::string& cmd)
{
    // 1. Resolve hostname or IP address ("localhost", "127.0.0.1", etc.)
    addrinfo hints{};
    hints.ai_family = AF_INET;       // IPv4
    hints.ai_socktype = SOCK_STREAM; // TCP

    addrinfo* res = nullptr;
    std::string portStr = std::to_string(port);
    if (getaddrinfo(ip.c_str(), portStr.c_str(), &hints, &res) != 0)
    {
        return "Error: Could not resolve host " + ip + "\n";
    }

    // Create client socket
    int sockFd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (sockFd < 0)
    {
        freeaddrinfo(res);
        perror("#include <mutex>socket failed");
        return "";
    }

    // Connect to the server
    if (connect(sockFd, res->ai_addr, res->ai_addrlen) < 0)
    {
        freeaddrinfo(res);
        close(sockFd);
        perror("connect failed");
        return "";
    }
    freeaddrinfo(res);

    // Send the idbsh command
    if (send(sockFd, cmd.c_str(), cmd.size(), 0) < 0)
    {
        close(sockFd);
        perror("send failed");
        return "";
    }

    // Read the server's response until the server closes the connection
    std::string response;
    char buffer[4096];
    ssize_t bytesRead;
    while ((bytesRead = recv(sockFd, buffer, sizeof(buffer) - 1, 0)) > 0)
    {
        buffer[bytesRead] = '\0';
        response += buffer;
    }

    close(sockFd);
    return response;
}

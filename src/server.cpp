#include "server.h"
#include <iostream>
#include <unistd.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>

Server::Server(int port) : port(port), server_fd(-1), running(false), pool(4) {}

Server::~Server() {
    stop();
}

void Server::start() {
    struct sockaddr_in address;
    int opt = 1;

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attaching socket to port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, 
                   &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    // Bind
    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen
    if (listen(server_fd, 10) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    running = true;
    std::cout << "Server started on port " << port << std::endl;

    acceptClients();
}

void Server::stop() {
    running = false;

    if (server_fd != -1) {
        close(server_fd);
        server_fd = -1;
    }

    // Join all client threads
    std::lock_guard<std::mutex> lock(thread_mutex);
    for (auto &t : threads) {
        if (t.joinable()) t.join();
    }
    threads.clear();

    std::cout << "Server stopped." << std::endl;
}

void Server::acceptClients() {

  //write the remaining threadpool code here whil acceptin the clients 
    struct sockaddr_in client_address;
    socklen_t addrlen = sizeof(client_address);

    while (running) {
        int client_fd = accept(server_fd, (struct sockaddr*)&client_address, &addrlen);
        if (client_fd < 0) {
            if (running) perror("accept");
            continue;
        }

        std::cout << "Client connected: " << inet_ntoa(client_address.sin_addr) << std::endl;

        std::lock_guard<std::mutex> lock(thread_mutex);
        threads.emplace_back(&Server::handleClient, this, client_fd);
    }
}

void Server::handleClient(int client_fd) {
    char buffer[1024] = {0};
    std::string welcome = "Hello from server\n";
    send(client_fd, welcome.c_str(), welcome.size(), 0);

    while (true) {
        int valread = read(client_fd, buffer, sizeof(buffer));
        if (valread <= 0) {
            std::cout << "Client disconnected." << std::endl;
            break;
        }
        buffer[valread] = '\0';
        std::cout << "Client says: " << buffer;

        std::string response = "Echo: " + std::string(buffer);
        send(client_fd, response.c_str(), response.size(), 0);
    }

    close(client_fd);
}

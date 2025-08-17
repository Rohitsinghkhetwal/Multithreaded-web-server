#include "client_handler.h"
#include <unistd.h>
#include <iostream>
#include <string>
#include <thread>
#include <arpa/inet.h>
#include <cstring>

static constexpr int RECV_BUFSZ = 4096;

void handle_client(int client_fd, sockaddr_in client_addr) {
    // log who connected
    std::cout << "Client " << inet_ntoa(client_addr.sin_addr) << ":"
              << ntohs(client_addr.sin_port) << " connected\n";

    // read request
    char buffer[RECV_BUFSZ] = {0};
    ssize_t n = read(client_fd, buffer, sizeof(buffer) - 1);
    if (n <= 0) {
        close(client_fd);
        return;
    }

    std::cout << "---request start---\n" << buffer << "---request end---\n";

    // response
    std::string body = "<html><body><h1>Hello from C++ 🚀</h1></body></html>";
    std::string response =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Content-Length: " + std::to_string(body.size()) + "\r\n"
        "Connection: close\r\n\r\n" + body;

    write(client_fd, response.c_str(), response.size());
    close(client_fd);

    std::cout << "Client " << inet_ntoa(client_addr.sin_addr) << ":"
              << ntohs(client_addr.sin_port) << " disconnected\n";
}

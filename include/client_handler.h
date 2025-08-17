#ifndef CLIENT_HANDLER_H
#define CLIENT_HANDLER_H

#include <netinet/in.h>

void handle_client(int client_fd, sockaddr_in client_addr);

#endif

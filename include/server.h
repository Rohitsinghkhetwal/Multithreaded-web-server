#ifndef SERVER_H
#define SERVER_H

#include <string>
#include <thread>
#include <vector>
#include <atomic>
#include <mutex>
#include "threadpool.h"

class Server {
public:
    Server(int port);
    ~Server();

    void start();
    void stop();

private:
    int server_fd;
    int port;
    std::atomic<bool> running;

    std::vector<std::thread> threads;
    std::mutex thread_mutex;
    ThreadPool pool;


    void acceptClients();
    void handleClient(int client_fd);
};

#endif // SERVER_H

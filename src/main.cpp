#include "server.h"

int main() {
    Server server(9090); 
    server.start();
    return 0;
}

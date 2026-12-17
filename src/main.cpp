// This is the main entrypoint for the async-epoll-kqueue-server

#include <iostream>
#include <thread>
#include "include/core.h"

int main() {
    std::cout << "Starting async-epoll-kqueue-server..." << std::endl;
    AsyncEpollKQueueServer server; // Assuming AsyncEpollKQueueServer is defined in core.h
    server.run(); // Start the server
    std::cout << "Server started and running." << std::endl;
    std::this_thread::sleep_for(std::chrono::hours(1)); // Keep the main thread alive to keep the server running
    std::cout << "Server shutting down..." << std::endl;
    server.shutdown(); // Shutdown the server
    std::cout << "Server shut down." << std::endl;
    return 0;
}
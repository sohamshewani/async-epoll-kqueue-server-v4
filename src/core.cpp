#include "core.h"
#include "connection_pool.cpp"
#include "request_handler.cpp"
#include "logging.cpp"

namespace async_server {

Core::Core() : epoll_fd(-1) {
    initEpoll();
}

Core::~Core() {
    close(epoll_fd);
    for (auto& conn : connections) {
        close(conn.second->fd);
    }
}

void Core::run() {
    while (true) {
        int num_events = epoll_wait(epoll_fd, events.data(), events.size(), -1);
        if (num_events == -1) {
            std::cerr << "Error in epoll_wait: " << std::strerror(errno) << std::endl;
            continue;
        }
        for (int i = 0; i < num_events; ++i) {
            int fd = events[i].data.fd;
            if (fd == -1) {
                break;
            }
            handleEvents(fd);
        }
    }
}

void Core::initEpoll() {
    epoll_fd = epoll_create1(0);
    if (epoll_fd == -1) {
        std::cerr << "Failed to create epoll instance: " << std::strerror(errno) << std::endl;
        exit(EXIT_FAILURE);
    }
}

void Core::addSocketToEpoll(int socket_fd) {
    epoll_event event;
    event.events = EPOLLIN | EPOLLET;
    event.data.fd = socket_fd;
    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, socket_fd, &event) == -1) {
        std::cerr << "Failed to add socket to epoll: " << std::strerror(errno) << std::endl;
    }
}

void Core::handleEvents(int fd) {
    if (events[fd].events & EPOLLIN) {
        handleConnection(fd);
    }
    if (events[fd].events & EPOLLOUT) {
        handleRequest(fd);
    }
}

void Core::handleConnection(int socket_fd) {
    // Implement connection handling logic
    // Example: Create a new connection
    connections[socket_fd] = std::make_shared<Connection>();
    addSocketToEpoll(socket_fd);
}

void Core::handleRequest(int socket_fd) {
    // Implement request handling logic
    // Example: Use request_handler to process the request
}

} // namespace async_server

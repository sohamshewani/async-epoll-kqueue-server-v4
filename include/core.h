#ifndef _CORE_H_
#define _CORE_H_

#include <functional>
#include <unordered_map>
#include <vector>
#include <memory>
#include <sys/epoll.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <unistd.h>
#include <iostream>

// Define the core event loop class
namespace async_server {
class Core {
public:
    Core();
    ~Core();
    void run();

private:
    void initEpoll();
    void addSocketToEpoll(int socket_fd);
    void handleEvents();
    void handleConnection(int socket_fd);
    void handleRequest(int socket_fd);

    std::unordered_map<int, std::shared_ptr<Connection>> connections;
    int epoll_fd;
    std::vector<epoll_event> events;
};

// Define the connection class
struct Connection {
    int fd;
    std::function<void(int)> on_close;
};

} // namespace async_server

#endif // _CORE_H_

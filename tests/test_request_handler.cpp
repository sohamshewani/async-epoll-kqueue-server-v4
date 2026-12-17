#include <gtest/gtest.h>
#include "request_handler.cpp"

TEST(RequestHandlerTest, HandleRequest) {
    RequestHandler handler;
    int socket_fd = 12345; // Example socket file descriptor
    handler.handleRequest(socket_fd);
}

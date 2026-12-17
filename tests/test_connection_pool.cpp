#include <gtest/gtest.h>
#include "connection_pool.cpp"

TEST(ConnectionPoolTest, CreateAndCloseConnection) {
    ConnectionPool pool;
    int socket_fd = 12345; // Example socket file descriptor
    pool.createConnection(socket_fd);
    pool.closeConnection(socket_fd);
}

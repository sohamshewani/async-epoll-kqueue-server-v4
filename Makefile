# Makefile for async-epoll-kqueue-server

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -g -Iinclude
OBJS = src/core.o src/connection_pool.o src/request_handler.o src/logging.o

all: async-epoll-kqueue-server

async-epoll-kqueue-server: $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ -lpthread

src/%.o: src/%.cpp include/core.h
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) async-epoll-kqueue-server

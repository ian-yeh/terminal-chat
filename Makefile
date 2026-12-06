all: server client

server: src/server.cpp src/chat.cpp src/chat.hpp
	clang++ -std=c++20 -o server src/server.cpp src/chat.cpp

client: src/client.cpp src/chat.cpp src/chat.hpp
	clang++ -std=c++20 -o client src/client.cpp src/chat.cpp

clean:
	rm -f server client

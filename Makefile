all: server client

server: server.cpp chat.cpp chat.hpp
	clang++ -std=c++20 -o server server.cpp chat.cpp

client: client.cpp chat.cpp chat.hpp
	clang++ -std=c++20 -o client client.cpp chat.cpp

clean:
	rm -f server client

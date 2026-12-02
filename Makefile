all: server client

server: server.c chat.c chat.h
	clang -o server server.c chat.c

client: client.c chat.c chat.h
	clang -o client client.c chat.c

clean:
	rm -f server client

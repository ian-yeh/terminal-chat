all: server client

server: server.c
	clang -o server server.c

client: client.c
	clang -o client client.c

clean:
	rm -f server client

#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>

int main() {
  size_t bufferSize = 1000;
  const char *portNumber = "6969";
  const int backlog = 1;
  int serverSocket;

  // what does addrinfo do? it prepares the socket address structures
  // for future use. from the netdb.h library.
  // more importantly, it includes *ai_next, the next node
  //
  // *results is a pointer to an addrinfo struct.
  // it needs to be populated, and then getaddrinfo will give the address
  // that results points to through a malloc() call.
  struct addrinfo hints;
  memset(&hints, 0, sizeof(struct addrinfo));
  struct addrinfo *results;
  struct addrinfo *record;
  hints.ai_family = AF_INET;
  hints.ai_socktype = SOCK_STREAM;
  hints.ai_protocol = IPPROTO_TCP;

  // this gives you results, a linked list of addresses
  if ((getaddrinfo(NULL, portNumber, &hints, &results)) != 0) {
    perror("Failed to translate server socket.");
    exit(EXIT_FAILURE);
  }
  printf("Server socket translated.\n");

  // what does socket() do?
  // domain (address family): IPv4 or IPv6
  // type: stream or datagram (SOCK_STREAM / SOCK_DGRAM)
  // protocol: TCP or UDP: already implied from type, so just pass in 0
  // returns a small int if successful, -1 if failure
  // socket(int domain, int type, int protocol);
  // serverSocket is the socket file descriptor
  for (record = results; record != NULL; record = record->ai_next) {
    serverSocket = socket(record->ai_family, record->ai_socktype, record->ai_protocol);
    if (serverSocket == -1) continue;
    int enable = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &enable, sizeof(int));

    // bind assigns a port to the serverSocket - basically in this for loop
    // we are waiting for something to succeed
    if (bind(serverSocket, record->ai_addr, record->ai_addrlen) == 0) break;
    close(serverSocket);
  }

  freeaddrinfo(results);

  printf("Server created and bound.\n");

  // start listening to the socket that we binded to
  if (listen(serverSocket, backlog) == -1) {
    perror("Failed to start server socket listen.");
    return EXIT_FAILURE;
  }

  printf("Server started listening.\n");

  while (1) {
    printf("Server still running.\n");

    int clientSocket;
    struct sockaddr clientAddress;
    socklen_t clientAddressLength = sizeof(clientAddress);

    if ((clientSocket = accept(serverSocket, &clientAddress, &clientAddressLength)) < 0) {
      perror("Failed to accept client socket.");
      return EXIT_FAILURE;
    }

    printf("Client accepted.\n");

    char buffer[bufferSize];

    int receive_result = recv(clientSocket, buffer, sizeof(buffer), 0);
    if (receive_result == -1) {
      perror("Failed to receive messages.");
      return EXIT_FAILURE;
    } else {
      char *reply = "Hello back from the server";
      int response_result = send(clientSocket, reply, strlen(reply), 0); 
      if (response_result == -1) {
        perror("Failed to send reply.");
      }
    }

    printf("Received Message: %s\n", buffer);

    close(clientSocket);
    printf("Client socket closed.\n");
  }

  return EXIT_SUCCESS;
}

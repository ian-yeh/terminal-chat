#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>

#include "chat.hpp"

int main() {
  size_t buffer_size = 1000;
  const char *port_number = "6969";
  const int backlog = 1;
  int server_socket;

  struct addrinfo hints;
  memset(&hints, 0, sizeof(struct addrinfo));
  struct addrinfo *results;
  struct addrinfo *record;
  hints.ai_family = AF_INET;
  hints.ai_socktype = SOCK_STREAM;
  hints.ai_protocol = IPPROTO_TCP;

  // this gives you results, a linked list of addresses
  if ((getaddrinfo(NULL, port_number, &hints, &results)) != 0) {
    perror("Failed to translate server socket.");
    exit(EXIT_FAILURE);
  }
  printf("Server socket translated.\n");

  // serverSocket is the socket file descriptor
  for (record = results; record != NULL; record = record->ai_next) {
    server_socket = socket(record->ai_family, record->ai_socktype, record->ai_protocol);
    if (server_socket == -1) continue;
    int enable = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &enable, sizeof(int));

    // bind assigns a port to the serverSocket - basically in this for loop
    // we are binding to the first socket we can
    if (bind(server_socket, record->ai_addr, record->ai_addrlen) == 0) break;
    close(server_socket);
  }

  freeaddrinfo(results);

  printf("Server created and bound.\n");

  // start listening to the socket that we binded to
  if (listen(server_socket, backlog) == -1) {
    perror("Failed to start server socket listen.");
    return EXIT_FAILURE;
  }
  printf("Server started listening.\n");

  int client_socket;
  struct sockaddr client_address;
  socklen_t client_addr_len = sizeof(client_address);

  client_socket = accept(server_socket, &client_address, &client_addr_len);
  if (client_socket == -1) {
    perror("Unable to establish connection with client.");
    return EXIT_FAILURE;
  }
  printf("Client accepted.\n");

  ChatState chat_state = {
      .chat_turn = User::Client,
      .chat_in_progress = 1,
      .chat_user = User::Server,
  };

  int chat_result = chat(client_socket, &chat_state);

  // close the client_socket after its used
  close(client_socket);
  printf("Client socket closed.\n");

  return EXIT_SUCCESS;
}

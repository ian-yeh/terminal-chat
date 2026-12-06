#include <netdb.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#include "chat.hpp"

int main() {
  const char *host_name = "127.0.0.1";
  const char *port_number = "6969";
  int client_socket;

  struct addrinfo hints;
  memset(&hints, 0, sizeof(hints));

  struct addrinfo *result;
  struct addrinfo *record;

  hints.ai_socktype = SOCK_STREAM;

  if ((getaddrinfo(host_name, port_number, &hints, &result)) != 0) {
    perror("Failed to get address info.");
    return EXIT_FAILURE;
  }

  printf("Client socket translated.\n");

  for (record = result; record != NULL; record = record->ai_next) {
    client_socket = socket(record->ai_family, record->ai_socktype, record->ai_protocol);
    if (client_socket == -1) continue;

    // connect to the first socket we can find
    if (connect(client_socket, record->ai_addr, record->ai_addrlen) != -1) break;
    close(client_socket);
  }

  if (record == NULL) {
    perror("Failed to connect to client socket.");
    return EXIT_FAILURE;
  }
  printf("Client socket created and connected.\n");

  std::string message = "Hi Hello From Client.";

  ChatState chat_state = {
      .chat_turn = User::Client,
      .chat_in_progress = 1,
      .chat_user = User::Client,
  };

  int chat_result = chat(client_socket, &chat_state);

  freeaddrinfo(result);
  close(client_socket);

  return EXIT_SUCCESS;
}

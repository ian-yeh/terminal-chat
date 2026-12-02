#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>

int main() {
  const char *hostName = "127.0.0.1";
  const char *portNumber = "6969";
  int clientSocket;

  struct addrinfo hints;
  memset(&hints, 0, sizeof(hints));

  struct addrinfo *result;
  struct addrinfo *record;

  hints.ai_socktype = SOCK_STREAM;

  if ((getaddrinfo(hostName, portNumber, &hints, &result)) != 0) {
    perror("Failed to get address info.");
    return EXIT_FAILURE;
  }

  printf("Client socket translated.\n");

  for (record = result; record != NULL; record = record->ai_next) {
    clientSocket = socket(record->ai_family, record->ai_socktype, record->ai_protocol);
    if (clientSocket == -1) continue;
    if (connect(clientSocket, record->ai_addr, record->ai_addrlen) != -1) break;
    close(clientSocket);
  }

  if (record == NULL) {
    perror("Failed to connect to client socket.");
    return EXIT_FAILURE;
  }

  printf("Client socket creaetd and connected.\n");
  char *message = "Hi hello world network";

  if (send(clientSocket, message, strlen(message), 0) == -1) {
    perror("Failed to send message.");
    return EXIT_FAILURE;
  } else {
    printf("Client message sent successfully.\n");
  }

  freeaddrinfo(result);
  close(clientSocket);

  return EXIT_SUCCESS;
}

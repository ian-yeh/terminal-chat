/*
 * This file contains methods for the server/client to send messages to one another
 * */
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include "chat.h"

// after both the client and server establish a connection
// they speak on the new socket file descriptor. we can send/recv freely
// on this.
int chat(int chat_socket, ChatState *chat) {
  printf("Socket that we are chatting on: %d\n", chat_socket);

  while (chat->chat_in_progress == 1) {
    if (chat->chat_turn == chat->chat_user) {
      char msg[200];
      int msg_len = 0;
      char ch;
      while (scanf("%c", &ch) != EOF) {
        if (ch == '\n') break;
        msg[msg_len] = ch;
        msg_len++; 
      }

      int send_result = send(chat_socket, msg, msg_len, 0);
      if (send_result == -1) {
        return EXIT_FAILURE;
      }

    } 
    else {
      int msg_size = 0;
      char msg[msg_size];     

      int recv_result = recv(chat_socket, msg, msg_size, 0);
      if (recv_result == -1) {
        return EXIT_FAILURE;
      }
      printf("%s\n", msg);
    }
    chat->chat_turn = !chat->chat_turn;
  };

  return EXIT_SUCCESS;
};

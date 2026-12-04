/*
 * This file contains methods for the server/client to send messages to one another
 * */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include "chat.h"

// after both the client and server establish a connection
// they speak on the new socket file descriptor. we can send/recv freely
// on this.
int chat(int chat_socket, ChatState *chat) {
  printf("Socket that we are chatting on: %d\n", chat_socket);

  char *current_user = "client";
  char *other_user = "server";
  if (chat->chat_user == 0) {
    current_user = "server";
    other_user = "client";
  }

  while (chat->chat_in_progress == 1) {

    if (chat->chat_turn == chat->chat_user) {
      char msg[200];
      int msg_len = 0;
      char ch;

      printf("%s: ", current_user);
      while (scanf("%c", &ch) != EOF) {
        if (ch == '\n') break;
        msg[msg_len] = ch;
        msg_len++; 
      }
      msg[msg_len] = '\0';

      if (msg_len == 0) continue;

      if (strcmp(msg, "quit") == 0) {
        chat->chat_in_progress = 0;
      } else {
        int send_result = send(chat_socket, msg, msg_len, 0);
        if (send_result == -1) {
          return EXIT_FAILURE;
        }
      }

    } 
    else {
      int msg_size = 200;
      char msg[msg_size];     

      int recv_result = recv(chat_socket, msg, msg_size, 0);
      if (recv_result == -1) {
        return EXIT_FAILURE;
      } else if (recv_result == 0) {
        chat->chat_in_progress = 0;
        break;
      }

      if (recv_result > msg_size - 1) {
        msg[msg_size - 1] = '\0'; 
      } else {
        msg[recv_result] = '\0';
      }
      printf("%s: %s\n", other_user, msg);
    }
    chat->chat_turn = !chat->chat_turn;
  };

  return EXIT_SUCCESS;
};

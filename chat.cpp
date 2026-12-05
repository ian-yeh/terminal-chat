/*
 * This file contains methods for the server/client to send messages to one another
 * */
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>

#include <string>
#include <iostream>

#include "chat.hpp"

// after both the client and server establish a connection
// they speak on the new socket file descriptor. we can send/recv freely
// on this.
int chat(int chat_socket, ChatState *chat) {
  printf("Socket that we are chatting on: %d\n", chat_socket);

  std::string current_user = "client";
  std::string other_user = "server";
  if (chat->chat_user == User::Server) {
    current_user = "server";
    other_user = "client";
  }

  while (chat->chat_in_progress == 1) {

    if (chat->chat_turn == chat->chat_user) {
      std::string msg; // replaces char msg[200] and msg_len
      std::cout << current_user << ": " << std::flush;

      if (!std::getline(std::cin, msg)) {
        chat->chat_in_progress = 0;
        break;
      };
      size_t msg_len = msg.size();

      if (msg_len == 0) continue; // same as msg_len == 0

      if (msg == "quit") {
        chat->chat_in_progress = 0;
      } else {
        int send_result = send(chat_socket, msg.data(), msg_len, 0);
        if (send_result == -1) {
          return EXIT_FAILURE;
        }
      }

    } else {
      std::string msg(200, '\0');
      size_t msg_size = msg.size();

      int recv_result = recv(chat_socket, msg.data(), msg.size(), 0);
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
      std::cout << other_user << ": " << msg << std::endl;
    }
    chat->chat_turn = chat->chat_turn == User::Server ? User::Client : User::Server;
  };

  return EXIT_SUCCESS;
};

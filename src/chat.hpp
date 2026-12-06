enum class User : int { Server, Client };

struct ChatState {
  User chat_turn;
  int chat_in_progress;
  User chat_user;
};

int chat(int chat_socket, ChatState *chat);

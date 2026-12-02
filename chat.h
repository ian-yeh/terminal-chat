#define SERVER 0
#define CLIENT 1

typedef struct {
  int chat_turn;
  int chat_in_progress;
  int chat_user;
} ChatState;

int chat(int chat_socket, ChatState *chat);

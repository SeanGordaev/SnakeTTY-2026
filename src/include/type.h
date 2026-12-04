#ifndef GUARD_TYPE
#define GUARD_TYPE

#include <sys/stat.h>
typedef struct snake {
  short x;
  short y;
  char body;
} Snake;

typedef struct snake_node {
  Snake S;
  struct snake_node* next_node;
} Snake_Node;

typedef struct console_size{
  short w;
  short h;
} Console_size;

typedef struct user_move {
  char on_x; // 1 - rigth; -1 - left
  char on_y; // 1 - up; -1 - down
} User_move;

static const char Apple_Char = 'A';
typedef struct apple {
    short x;
    short y;
} Apple;

#endif

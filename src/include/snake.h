#ifndef GUARD_SNAKE
#define GUARD_SNAKE

#include "type.h"

void move_the_snake_node(Snake_Node *sn);
void move_the_snake_head(Snake_Node *sn, const User_move *mv);
void move_the_snake(Snake_Node *sn, const User_move *mv);
void add_node_snake(Snake_Node *sh, const User_move *um);
void free_snake(Snake_Node *sn);

#endif

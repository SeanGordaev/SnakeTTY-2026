#include <stdlib.h>
#include "snake.h"
#include "type.h"

void move_the_snake_node(Snake_Node *sn) {
  Snake_Node *sn_pos = sn;
  short pre_x = sn_pos->S.x;
  short pre_y = sn_pos->S.y;

  sn_pos = sn_pos->next_node;

  while (sn_pos != NULL) {
    sn_pos->S.x ^= pre_x;
    sn_pos->S.y ^= pre_y;

    pre_x ^= sn_pos->S.x;
    pre_y ^= sn_pos->S.y;

    sn_pos->S.x ^= pre_x; // Swap x
    sn_pos->S.y ^= pre_y; // Swap y

    sn_pos = sn_pos->next_node;
  }
}

void move_the_snake_head(Snake_Node *sn, const User_move *mv) {
  sn->S.x += mv->on_x;
  sn->S.y += mv->on_y;
}

void move_the_snake(Snake_Node *sh, const User_move *mv) {
  move_the_snake_node(sh);
  move_the_snake_head(sh, mv);
}

void add_node_snake(Snake_Node *sh, const User_move *um) {
  Snake_Node *snake_end = sh;

  while (snake_end->next_node != NULL) { snake_end = snake_end->next_node; }

  Snake_Node *new_node = malloc(sizeof(Snake_Node));
  if (new_node == NULL) {
    return;
  }
  new_node->S.body = 's';
  new_node->S.x = snake_end->S.x - um->on_x;
  new_node->S.y = snake_end->S.y - um->on_y;

  new_node->next_node = NULL;

  snake_end->next_node = new_node;
}

void free_snake(Snake_Node *sn) {
    if (sn == NULL) return;
    if (sn->next_node != NULL) free_snake(sn->next_node);
    free(sn);

}

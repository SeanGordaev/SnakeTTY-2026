#include <stddef.h>
#include "screen.h"
#include "type.h"

int snake_stand_on(short x, short y, const Snake_Node *sh) {
  const Snake_Node *snake_node = sh;

  while (snake_node != NULL) {
    if (snake_node->S.x == x && snake_node->S.y == y)
      return 1;

    snake_node = snake_node->next_node;
  }

  return 0;
}

void draw_screen(char *screen, const Console_size *size, const Snake_Node *snake_head) {
  for (short y = 0; y < size->h; ++y) {
    for (short x = 0; x < size->w; ++x) {
      int index = x + y * size->w;

      if (snake_stand_on(x, y, snake_head)) {
        screen[index] = snake_head->S.body;
      }
      else {
        screen[index] = ((y == size->h - 1 || y == 1) || (x == size->w - 1 || x == 0)) ? '#' : ' ';
      }
    }
  }
}

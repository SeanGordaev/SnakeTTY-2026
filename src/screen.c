#include <stddef.h>
#include "screen.h"
#include "type.h"

char snake_stand_on(short x, short y, const Snake_Node *sh) {
  const Snake_Node *sn_pos = sh;

  while (sn_pos != NULL) {
    if (sn_pos->S.x == x && sn_pos->S.y == y) return sn_pos->S.body;

    sn_pos = sn_pos->next_node;
  }

  return 'N'; // means that not any of nodes of snake are on the position
}

int apple_stand_on(short x, short y, const Apple *apples, short size) {
    for (short i = 0; i < size; ++i)
        if (apples[i].x == x && apples[i].y == y) return 1;

    return 0;
}

void draw_screen(char *screen, const Console_size *size, const Snake_Node *snake_head, Apple *apples, short apples_size) {
    for (short y = 0; y < size->h; ++y) {
        for (short x = 0; x < size->w; ++x) {
            int index = x + y * size->w;

            if (apple_stand_on(x, y, apples, apples_size)) {
                screen[index] = Apple_Char;
                continue;
            }

            char snake_char = snake_stand_on(x, y, snake_head);
            if (snake_char != 'N') {
                screen[index] = snake_char;
                continue;
            }

            screen[index] = ((y == size->h - 1 || y == 1) || (x == size->w - 1 || x == 0)) ? '#' : ' ';
        }
    }
}

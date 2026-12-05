#include "type.h"
#include "snake.h"
#include "apple.h"
#include <stdlib.h>
#include <time.h>

void spawn_apples_impl(Apple *apples, short count, const Console_size *cs, short index) {
    srand(time(NULL));
    short padding = 2;

    if (index != -1) {
        apples[index].x = rand() % (cs->w - 2 * padding) + padding; // 2 to cs->w - 2
        apples[index].y = rand() % (cs->h - 2 * padding) + padding; // 2 to cs->h - 2
    } else {
        for (short i = 0; i < count; i++) {
            apples[i].x = rand() % (cs->w - 2 * padding) + padding; // 2 to cs->w - 2
            apples[i].y = rand() % (cs->h - 2 * padding) + padding; // 2 to cs->h - 2
        }
    }
}


void check_snake_on_apple(Snake_Node *sh, Apple *apples, short size, const User_move *um, const Console_size *cs) {
    for (short i = 0; i < size; ++i) {
        if (apples[i].x == -1) continue;

        if (apples[i].x == sh->S.x && apples[i].y == sh->S.y) {
            apples[i].x = -1;
            apples[i].y = -1;
            spawn_apples(apples, size, cs, i);
            add_node_snake(sh, um);
        }
    }
}

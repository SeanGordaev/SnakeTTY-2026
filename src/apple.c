#include "type.h"
#include <stdlib.h>
#include <time.h>

void spawn_apples(Apple *apples, short count, Console_size *cs) {
    srand(time(NULL));
    short padding = 2;

    for (short i = 0; i < count; i++) {
        apples[i].x = rand() % (cs->w - 2 * padding + 1) + padding; // 2 to cs->w - 2
        apples[i].y = rand() % (cs->h - 2 * padding + 1) + padding; // 2 to cs->h - 2
    }
}

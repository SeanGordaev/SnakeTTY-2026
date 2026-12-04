#ifndef GUARD_SCREEN
#define GUARD_SCREEN

#include "type.h"

char snake_stand_on(short x, short y, const Snake_Node *sh);
void draw_screen(char *screen, const Console_size *size, const Snake_Node *snake_head, Apple *apples, short apples_size);


#endif

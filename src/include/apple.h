#ifndef GUARD_APPLE
#define GUARD_APPLE
#include "type.h"

void spawn_apples_impl(Apple *apples, short count, const Console_size *cs, short index);

#define spawn_apples_3(a, b, c) spawn_apples_impl(a, b, c, -1)
#define spawn_apples_4(a, b, c, d) spawn_apples_impl(a, b, c, d)
#define GET_MACRO(_1, _2, _3, _4, NAME, ...) NAME
#define spawn_apples(...) GET_MACRO(__VA_ARGS__, spawn_apples_4, spawn_apples_3)(__VA_ARGS__)

void check_snake_on_apple(Snake_Node *sh, Apple *apples, short size, const User_move *um, const Console_size *cs);

#endif

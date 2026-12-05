#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include "screen.h"
#include "snake.h"
#include "type.h"
#include "apple.h"


int detect_key_press(User_move *mv) {
  short speed = 1;

  if (GetKeyState('D') & 0x8000) {
    mv->on_x = 1 * speed;
    mv->on_y = 0;

    return 0;
  }
  else if (GetKeyState('A') & 0x8000) {
    mv->on_x = -1 * speed;
    mv->on_y = 0;

    return 0;
  }
  else if (GetKeyState('W') & 0x8000) {
    mv->on_y = -1 * speed;
    mv->on_x = 0;

    return 0;
  }
  else if (GetKeyState('S') & 0x8000) {
    mv->on_y = 1 * speed;
    mv->on_x = 0;

    return 0;
  }

  return 1;
}


int main() {
    // ---- Console setup

    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);

    // Console Size
    Console_size size;
    size.w = csbi.srWindow.Right - csbi.srWindow.Left + 1; // size of console in X (how mush chars can)
    size.h = csbi.srWindow.Bottom - csbi.srWindow.Top + 1; // size of console in Y (how mush chars can)

    // Screen array
    char screen[size.w * size.h + 1]; // the chars count -> screen size
    screen[size.w * size.h] = '\0'; // end of line

    // ---- Player

    // Snake
    Snake_Node *snake_head = malloc(sizeof(Snake_Node));
    snake_head->S.x = size.w / 2;
    snake_head->S.y = size.h / 2;
    snake_head->S.body = 'H';
    snake_head->next_node = NULL;

    // user's move
    User_move user_move;
    user_move.on_x = 0;
    user_move.on_y = 0;

    // Apple
    short current_counter_apple = 4;
    Apple apples[current_counter_apple];
    spawn_apples(apples, current_counter_apple, &size);


    while (1) {
    // ------| Draw Screen |------
    draw_screen(screen, &size, snake_head, apples, current_counter_apple); // Create screen
    printf("%s\n", screen); // draw screen
    // ---------------------------

    // ------| User Key Press |------
    detect_key_press(&user_move); // detect
    // ---------------------------

    move_the_snake(snake_head, &user_move);

    check_snake_on_apple(snake_head, apples, current_counter_apple, &user_move, &size);

    if (user_move.on_x == 0) Sleep(35);
    else Sleep(25);
    }

    free_snake(snake_head);

    getc(stdin);
    return 0;
}

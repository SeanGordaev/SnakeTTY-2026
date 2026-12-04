#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include "screen.h"
#include "snake.h"
#include "type.h"
#include "apple.h"

CONSOLE_SCREEN_BUFFER_INFO csbi;

int detect_key_press(User_move *mv, Console_size *console_size) {
  short speed = 1;
  float console_aspect = ((float)console_size->w / console_size->h) / 2;

  if (GetKeyState('D') & 0x8000) {
    mv->on_x = 1 * speed * console_aspect;
    mv->on_y = 0;

    return 0;
  }
  else if (GetKeyState('A') & 0x8000) {
    mv->on_x = -1 * speed * console_aspect;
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

  // Console Size
  GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);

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
  Apple apples[4];
  short current_counter_apple = 3;
  spawn_apples(apples, current_counter_apple, &size);

  while (1) {
    // ------| Draw Screen |------
    draw_screen(screen, &size, snake_head, apples, current_counter_apple); // Create screen
    printf("%s\n", screen); // draw screen
    // ---------------------------

    // ------| User Key Press |------
    detect_key_press(&user_move, &size); // detect

    if (GetKeyState('F') & 0x8000) {
        add_node_snake(snake_head, &user_move);
    }
    // ---------------------------

    move_the_snake(snake_head, &user_move);

    Sleep(50);
  }

  free_snake(snake_head);

  getc(stdin);
  return 0;
}

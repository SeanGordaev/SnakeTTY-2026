#include "type.h"
#include <stdio.h>


void print_snake_node(Snake_Node *sh) {
  Snake_Node *sh_pos = sh;
  int i = 0;
  while (sh_pos != NULL) {
    i++;
    printf("%d: %d, %d\n", i, sh_pos->S.x, sh_pos->S.y);

    sh_pos = sh_pos->next_node;
  }
  printf("\n");
}

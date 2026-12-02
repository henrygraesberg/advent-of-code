#include <stdio.h>
#include <stdint.h>
#include "../readfile.h"

void swap(char* a, char* b) {
  int temp = *a;
  *a = *b;
  *b = temp;
}

#define BUFFER_SIZE 1024
int main(int argc, char *argv[]) {
  char input[BUFFER_SIZE];

  if (argc < 2) {
    printf("Usage: %s [input_filename]\n", argv[0]);
    return 0;
  }
  if (readfile(argv[1], input, BUFFER_SIZE) != 0) {
    printf("Error opening file %s\n", argv[1]);
    return 1;
  }

  char waypoints[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

  // Part 1
  uint32_t moved = 0;

  for (char* curr = input; *curr != '\n' && *curr != '\0'; curr++) {
    for (int i = moved + 1; 1; i++) {
      moved++;
      if (waypoints[i % 6] == *curr) break;
    }
  }

  printf("Part 1 solution: %d\n", moved);

  // Part 2
  moved = 0;

  for (char* curr = input; *curr != '\n' && *curr != '\0'; curr++) {
    int  passes = 0;
    char largest_step_char;

  repeat_check:
    largest_step_char = waypoints[(((moved % 6) - passes) + 6) % 6];
    for (char* c = curr; *c != '\n' && *c != '\0'; c++) {
      if (*c == largest_step_char) {
        swap(curr, c);
        goto largest_step_swapped;
      }
    }

    passes++;
    if (passes < 6)
      goto repeat_check;

  largest_step_swapped:
    for (int i = moved + 1; 1; i++) {
      moved++;
      if (waypoints[i % 6] == *curr) break;
    }
  }

  printf("Rearranged input: %sPart 2 solution: %d\n", input, moved);
}

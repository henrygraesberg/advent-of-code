#include <stdio.h>
#include <stdint.h>
#include "../readfile.h"

void swap(char* a, char* b) {
  int temp = *a;
  *a = *b;
  *b = temp;
}

#define BUFFER_SIZE 1024
#define WAYPOINTS_LEN 6
int main(int argc, char *argv[]) {
  char input[BUFFER_SIZE];

  if (argc < 2) {
    printf("Usage: %s [input_filename]\n", argv[0]);
    return 0;
  }
  int bytes_read;
  if ((bytes_read = readfile(argv[1], input, BUFFER_SIZE)) != 0) {
    if (bytes_read == -1)
      printf("Error opening file %s\n", argv[1]);
    if (bytes_read > 0)
      printf("File %s too large for the buffer\n", argv[1]);

    return 1;
  }

  const char waypoints[WAYPOINTS_LEN] = {'r', 'o', 'y', 'g', 'b', 'v'};

  // Part 1
  uint32_t moved = 0;

  for (char* curr = input; *curr != '\n' && *curr != '\0'; curr++) {
    for (int i = 0; i < WAYPOINTS_LEN; i++) if (waypoints[i] == *curr) goto valid;

    printf("File contains a char not in the waypoint set");
    return 1;

  valid:
    for (int i = moved + 1; 1; i++) {
      moved++;
      if (waypoints[i % WAYPOINTS_LEN] == *curr) break;
    }
  }

  printf("Part 1 solution: %d\n", moved);

  // Part 2
  moved = 0;

  for (char* curr = input; *curr != '\n' && *curr != '\0'; curr++) {
    int  passes = 0;
    char largest_step_char;

  repeat_check:
    largest_step_char = waypoints[(((moved % WAYPOINTS_LEN) - passes) + WAYPOINTS_LEN) % WAYPOINTS_LEN];
    for (char* c = curr; *c != '\n' && *c != '\0'; c++) {
      if (*c == largest_step_char) {
        swap(curr, c);
        goto largest_step_swapped;
      }
    }

    passes++;
    if (passes < WAYPOINTS_LEN)
      goto repeat_check;

  largest_step_swapped:
    for (int i = moved + 1; 1; i++) {
      moved++;
      if (waypoints[i % WAYPOINTS_LEN] == *curr) break;
    }
  }

  printf("Rearranged input: %sPart 2 solution: %d\n", input, moved);
}

#include <stdio.h>
#include <stdint.h>
#include "../readfile.h"

#define BUFFER_SIZE 102400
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

  char     waypoints[6] = {'r', 'o', 'y', 'g', 'b', 'v'};
  uint32_t moved = 0;

  for (char* curr = input; *curr != '\n' && *curr != '\0'; curr++) {
    for (int i = moved + 1; 1; i++) {
      moved++;
      if (waypoints[i % 6] == *curr) break;
    }
  }

  printf("Part 1 solution: %d\n", moved);
}

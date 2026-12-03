#include <stdio.h>
#include <errno.h>
#include <memory.h>
#include "../readfile.h"

int find_distance_to_next(char* line, unsigned int curr) {
  int distance = 0;

  for (char* c = &line[curr + 1]; *c != '\0'; c++) {
    distance++;

    if (*c == '#') return distance;
  }

  return -1;
}

int find_all_neighbors(char* line, int* distance_buf, size_t max_neighbors, unsigned int curr) {
  int neighbors = 0;
  int old_distance = 0;
  int current_distance = 0;

  while ((current_distance += find_distance_to_next(line, curr + current_distance)) != old_distance - 1) {
    distance_buf[neighbors] = current_distance;
    neighbors++;
    old_distance = current_distance;

    if (neighbors >= max_neighbors) break;
  }

  return neighbors;
}

#define BUFFER_LINES 256
#define BUFFER_LINE_LENGTH 256
int main(int argc, char* argv[]) {
  char input[BUFFER_LINES][BUFFER_LINE_LENGTH];

  if (argc < 2) {
    printf("Usage: %s [input_filename]\n", argv[0]);
    return 0;
  }

  unsigned int lines;
  FILE* f;
  if ((f = fopen(argv[1], "r")) == NULL) {
    printf("Error opening file %s\n", argv[1]);
    return 1;
  }

  for (lines = 0; lines < BUFFER_LINES; lines++) {
    char buffer[BUFFER_LINE_LENGTH];
    errno = 0;

    if (fgets(buffer, BUFFER_LINE_LENGTH, f) == NULL) {
      if (errno != 0) {
        printf("File %s too large for the buffer\n", argv[1]);
        return 1;
      } else break;
    }

    memcpy(&input[lines], buffer, BUFFER_LINE_LENGTH);
  }
  fclose(f);

  int squares = 0;

  for (int i = 0; i < lines; i++) {
    char c = '.'; // Define c at start to prevent it being garbage equating to newline
    for (int j = 0; c != '\n'; j++) {
      c = input[i][j];
      if (c != '#') continue;

      int neighbor_buffer[64];
      int neighbors = find_all_neighbors(input[i], neighbor_buffer, 64, j);

      for (int k = i + 1; k < lines; k++) {
        if (input[k][j] != '#') continue;

        int below_neighbor_buffer[64];
        int below_neighbors = find_all_neighbors(input[k], below_neighbor_buffer, 64, j);

        for (int top = 0; top < neighbors; top++) {
          if (neighbor_buffer[top] != k - i) continue;

          for (int bottom = 0; bottom < below_neighbors; bottom++) if (neighbor_buffer[top] == below_neighbor_buffer[bottom]) squares++;
        }
      }
    }
  }

  printf("Part 1 solution: %d\n", squares);

  return 0;
}

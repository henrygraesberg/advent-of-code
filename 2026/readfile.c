#include <stdio.h>
#include "readfile.h"

int readfile(const char* filename, char* buffer, size_t max_size) {
  FILE* f;

  if ((f = fopen(filename, "r")) == NULL) {
    return -1;
  }

  size_t i = 0;

  for (int c = fgetc(f); c != EOF; c = fgetc(f)) {
    buffer[i] = (char)c;

    i++;

    if (i == max_size - 1) goto more_remaining;
  }

  buffer[i] = '\0';
  fclose(f);
  return 0;

more_remaining:
  buffer[max_size] = '\0';
  fclose(f);
  return i;
}

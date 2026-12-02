#include <stdio.h>
#include "readfile.h"

int readfile_from(const char* filename, char* buffer, size_t max_size, unsigned int from_byte) {
  FILE* f;

  if ((f = fopen(filename, "r")) == NULL) {
    return -1;
  }

  size_t i = 0;

  // Advance the file stream until the from_byte
  for (int i = 0; i < from_byte; i++) fgetc(f);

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

int readfile(const char* filename, char* buffer, size_t max_size) {
  return readfile_from(filename, buffer, max_size, 0);
}

#include <stdio.h>
#include "readfile.h"

int readfile(const char* filename, char* buffer, size_t max_size) {
  FILE* f;

  if ((f = fopen(filename, "r")) == NULL) {
    return -1;
  }

  fgets(buffer, max_size, f);

  fclose(f);
  return 0;
}

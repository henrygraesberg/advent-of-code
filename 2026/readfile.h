#include <stddef.h>

int readfile_from(const char* filename, char* buffer, size_t max_size, unsigned int from_byte);
int readfile(const char* filename, char* buffer, size_t max_size);

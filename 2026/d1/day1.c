#include <stdio.h>
#include "../readfile.h"

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int arr1[], int arr2[], int low, int high) {
  // Initialize pivot to be the first element
  int p = arr1[low];
  int i = low;
  int j = high;

  while (i < j) {

    // Find the first element greater than
    // the pivot (from starting)
    while (arr1[i] <= p && i <= high - 1) {
      i++;
    }

    // Find the first element smaller than
    // the pivot (from last)
    while (arr1[j] > p && j >= low + 1) {
      j--;
    }

    if (i < j) {
      swap(&arr1[i], &arr1[j]);
      swap(&arr2[i], &arr2[j]);
    }
  }
  swap(&arr1[low], &arr1[j]);
  swap(&arr2[low], &arr2[j]);
  return j;
}

void quicksort(int arr1[], int arr2[], int low, int high) {
  if (low < high) {
    // call partition function to find Partition Index
    int pi = partition(arr1,arr2, low, high);

    // Recursively call quickSort() for left and right
    // half based on Partition Index
    quicksort(arr1, arr2, low, pi - 1);
    quicksort(arr1, arr2, pi + 1, high);
  }
}

int atoi(char* str) {
  int result = 0;
  for (int i = 0; str[i] != '\0'; i++) {
    result = (result * 10) + str[i] - '0';
  }

  return result;
}

#define BUFFER_SIZE 102400
int main(int argc, char* argv[]) {
  char buf[BUFFER_SIZE];

  if (argc < 2) {
    printf("Usage: ./day1 [input_filename]\n");
    return 0;
  }
  int bytes_read;
  if ((bytes_read = readfile(argv[1], buf, BUFFER_SIZE)) != 0) {
    if (bytes_read == -1)
      printf("Error opening file %s\n", argv[1]);
    if (bytes_read > 0)
      printf("File %s too large for the buffer\n", argv[1]);

    return 1;
  }

  int    ids[1000];
  int    id_count[1000];
  size_t arr_count = 0;

  char temp[32];
  int i = 0;
  for (char *curr = buf; *curr != '\0'; curr++) {
    if (*curr != '\n') {
      temp[i] = *curr;

      i++;

      continue;
    }

    temp[i] = '\0';
    int int_id = atoi(temp);

    for (int j = 0; j < arr_count; j++) {
      if (ids[j] == int_id) {
        id_count[j]++;

        goto nextline;
      }
    }

    ids[arr_count] = int_id;
    id_count[arr_count] = 1;
    arr_count++;

  nextline:
    i = 0;
  }

  printf("pre\n");
  for (int i = 0; i < arr_count; i++) {
    printf("%d: %d\n", ids[i], id_count[i]);
  }

  quicksort(id_count, ids, 0, arr_count - 1);

  printf("post\n");
  for (int i = 0; i < arr_count; i++) {
    printf("%d: %d\n", ids[i], id_count[i]);
  }

  int id1 = ids[arr_count - 1];
  int id2 = ids[arr_count - 2];
  int id3 = ids[arr_count - 3];
  printf("Solution to part 1: %d\n", id1*id2*id3);

  id1 = ids[0];
  id2 = ids[1];
  id3 = ids[2];
  printf("Solution to part 2: %d\n", id1*id2*id3);

  return 0;
}

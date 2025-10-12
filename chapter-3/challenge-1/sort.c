#include "array.h"
#include "queue.h"
#include <getopt.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))

enum SortOrder { ASCENDING, DESCENDING, EITHER };
enum Mode { CHECK_SORTED, MERGE_SORT, W_SORT, Q_SORT };

void parse_cli(Array *ap, int argc, char *argv[argc + 1]) {
  for (int i = optind; i < argc; ++i) {
    insert_array(ap, strtod(argv[i], NULL));
  }
}

void parse_stdin(Array *ap) {
  char buff[128];
  char *token;
  const char *delimiter = " \n";

  while (fgets(buff, sizeof buff, stdin)) {
    token = strtok(buff, delimiter);
    // printf("%s,", token);
    while (token != NULL) {
      insert_array(ap, strtod(token, NULL));
      token = strtok(NULL, delimiter);
    }
  }
}

bool is_ascending(Array a) {
  for (int i = 1; i < a.size; i++) {
    if (a.values[i] < a.values[i - 1]) {
      return false;
    }
  }
  return true;
}

bool is_descending(Array a) {
  for (int i = 1; i < a.size; i++) {
    if (a.values[i - 1] < a.values[i])
      return false;
  }
  return true;
}

bool is_sorted(Array a, enum SortOrder order) {
  // Already sorted
  if (a.size == 0 || a.size == 1)
    return true;

  if (order == ASCENDING) {
    return is_ascending(a);
  } else if (order == DESCENDING) {
    return is_descending(a);
  } else {
    return (is_ascending(a) || is_descending(a));
  }
}

Array merge(Array a, Array b, enum SortOrder order) {
  Array merged;
  init_array(&merged, a.size + b.size);

  for (int i = 0, left = 0, right = 0; i < merged.reservedSize; i++) {
    double value;

    if (a.size <= left) {
      value = b.values[right++];
    } else if (b.size <= right) {
      value = a.values[left++];
    } else {
      if (order == ASCENDING || order == EITHER) {
        value = a.values[left] < b.values[right] ? a.values[left++]
                                                 : b.values[right++];
      } else {
        value = b.values[right] < a.values[left] ? a.values[left++]
                                                 : b.values[right++];
      }
    }

    insert_array(&merged, value);
  }

  free_array(&a);
  free_array(&b);
  return merged;
}

Array merge_sort(Array a, enum SortOrder order) {
  if (a.size == 0 || a.size == 1) {
    return copy_array(a, 0, a.size);
  }

  size_t mid = (a.size / 2);
  Array left = copy_array(a, 0, mid);
  Array right = copy_array(a, mid, a.size);

  return merge(merge_sort(left, order), merge_sort(right, order), order);
}

void w_merge(Array a, enum SortOrder order, size_t start, size_t mid,
             size_t end) {
  Queue leftQ = new_queue();
  Queue rightQ = new_queue();

  for (int i = start, r = mid; i < end; i++, r++) {
    if (i < mid) {
      push(&leftQ, a.values[i]);
    }
    if (r < end) {
      push(&rightQ, a.values[r]);
    }
    if (!leftQ.head) {
      a.values[i] = pop(&rightQ);
    } else if (!rightQ.head) {
      a.values[i] = pop(&leftQ);
    } else {
      if (order == ASCENDING || order == EITHER) {
        a.values[i] = peek(&leftQ) < peek(&rightQ) ? pop(&leftQ) : pop(&rightQ);
      } else { // DESCENDING
        a.values[i] = peek(&rightQ) < peek(&leftQ) ? pop(&leftQ) : pop(&rightQ);
      }
    }
  }
}

void w_sort(Array a, enum SortOrder order) {
  if (a.size == 1 || a.size == 0) {
    return;
  }

  for (size_t width = 1; width < a.size; width *= 2) {
    for (int i = 0; i < a.size; i += 2 * width) {
      w_merge(a, order, i, MIN(i + width, a.size),
              MIN(i + (2 * width), a.size));
    }
  }
}

void swap(double *a, double *b) {
  double temp = *a;
  *a = *b;
  *b = temp;
}

size_t partition(Array a, enum SortOrder order, size_t lo, size_t hi) {
  double pivot = a.values[hi];

  size_t i = lo;

  for (size_t j = lo; j < hi; j++) {
    if (order == ASCENDING || order == EITHER) {
      if (a.values[j] <= pivot) {
        swap(&(a.values[i++]), &(a.values[j]));
      }
    } else { // DESCENDING
      if (pivot <= a.values[j]) {
        swap(&(a.values[i++]), &(a.values[j]));
      }
    }
  }

  swap(&(a.values[i]), &(a.values[hi]));
  return i;
}

void q_sort(Array a, enum SortOrder order, int lo, int hi) {
  if (lo >= 0 && lo < hi) {
    int p = partition(a, order, lo, hi);
    q_sort(a, order, lo, p - 1);
    q_sort(a, order, p + 1, hi);
  }
}

int main(int argc, char *argv[argc + 1]) {
  // Defaults
  enum SortOrder order = EITHER;
  enum Mode mode = MERGE_SORT;

  // Parse command line options
  int opt;
  while ((opt = getopt(argc, argv, "acdmqw")) != -1) {
    switch (opt) {
    case 'a':
      order = order == DESCENDING ? EITHER : ASCENDING;
      break;
    case 'c':
      mode = CHECK_SORTED;
      break;
    case 'd':
      order = order == ASCENDING ? EITHER : DESCENDING;
      break;
    case 'm':
      mode = MERGE_SORT;
      break;
    case 'q':
      mode = Q_SORT;
      break;
    case 'w':
      mode = W_SORT;
      break;
    default:
      fprintf(stderr, "Usage: %s [OPTION]... [VALUE]...\n", argv[0]);
      return EXIT_FAILURE;
    }
  }

  // Parse input into array
  Array a;
  init_array(&a, 16);

  if (argc > optind) {
    parse_cli(&a, argc, argv);
  } else {
    parse_stdin(&a);
  }

  Array result;
  switch (mode) {
  case CHECK_SORTED:
    printf("%s", is_sorted(a, order) ? "true" : "false");
    break;
  case MERGE_SORT:
    result = merge_sort(a, order);
    print_array(result);
    free_array(&result);
    break;
  case Q_SORT:
    // In place quick sort.
    q_sort(a, order, 0, a.size - 1);
    print_array(a);
    break;
  case W_SORT:
    // In place merge sort.
    w_sort(a, order);
    print_array(a);
    break;
  default:
    fprintf(stderr, "Unknown mode! Panic!");
    break;
  }

  free_array(&a);
  return EXIT_SUCCESS;
}

#include <stdio.h>

#define MAX 50

void display(int *a, int n) {
  int i;

  if (n == 0) {
    printf("Array is empty.\n");
    return;
  }

  printf("\n----- Array -----\n");
  for (i = 0; i < n; i++)
    printf("%d ", *(a + i));
  printf("\n");
}

void bubble_sort(int *a, int n) {
  int i, j, temp, swapped;

  if (n == 0) {
    printf("Array is empty. Cannot sort.\n");
    return;
  }

  for (i = 0; i < n - 1; i++) {
    swapped = 0;
    for (j = 0; j < n - i - 1; j++) {
      if (*(a + j) > *(a + j + 1)) {
        temp = *(a + j);
        *(a + j) = *(a + j + 1);
        *(a + j + 1) = temp;
        swapped = 1;
      }
    }
    if (swapped == 0)
      break;
  }

  printf("Array sorted in ascending order.\n");
  display(a, n);
}

int is_sorted(int *a, int n) {
  int i;

  for (i = 0; i < n - 1; i++) {
    if (*(a + i) > *(a + i + 1))
      return 0;
  }

  return 1;
}

int binary_search_iterative(int *a, int n, int key) {
  int low, high, mid;

  low = 0;
  high = n - 1;

  while (low <= high) {
    mid = (low + high) / 2;

    if (*(a + mid) == key)
      return mid;
    else if (key < *(a + mid))
      high = mid - 1;
    else
      low = mid + 1;
  }

  return -1;
}

int binary_search_recursive(int *a, int low, int high, int key) {
  int mid;

  if (low > high)
    return -1;

  mid = (low + high) / 2;

  if (*(a + mid) == key)
    return mid;
  else if (key < *(a + mid))
    return binary_search_recursive(a, low, mid - 1, key);
  else
    return binary_search_recursive(a, mid + 1, high, key);
}

int main() {
  int a[MAX];
  int n, i, ch, key, index;

  printf("===== BINARY SEARCH =====\n");

  do {
    printf("Enter number of elements (1-%d): ", MAX);
    scanf("%d", &n);
  } while (n < 1 || n > MAX);

  printf("Enter %d elements:\n", n);
  for (i = 0; i < n; i++) {
    printf("a[%d]: ", i);
    scanf("%d", a + i);
  }
  display(a, n);

  do {
    printf("\n1.Display\n");
    printf("2.Bubble sort (ascending)\n");
    printf("3.Binary search (iterative)\n");
    printf("4.Binary search (recursive)\n");
    printf("5.Exit\n");
    printf("Enter choice: ");
    scanf("%d", &ch);

    if (ch == 1) {
      display(a, n);
    } else if (ch == 2) {
      bubble_sort(a, n);
    } else if (ch == 3) {
      if (!is_sorted(a, n)) {
        printf("Array is not sorted. Sort first (option 2).\n");
      } else {
        printf("Enter element to search: ");
        scanf("%d", &key);
        index = binary_search_iterative(a, n, key);
        if (index == -1)
          printf("Element %d not found.\n", key);
        else
          printf("Element %d found at index %d (position %d).\n", key, index, index + 1);
      }
    } else if (ch == 4) {
      if (!is_sorted(a, n)) {
        printf("Array is not sorted. Sort first (option 2).\n");
      } else {
        printf("Enter element to search: ");
        scanf("%d", &key);
        index = binary_search_recursive(a, 0, n - 1, key);
        if (index == -1)
          printf("Element %d not found.\n", key);
        else
          printf("Element %d found at index %d (position %d).\n", key, index, index + 1);
      }
    }
  } while (ch != 5);

  return 0;
}

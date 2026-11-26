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

int insert_beginning(int *a, int n, int element) {
  int i;

  if (n >= MAX) {
    printf("Cannot insert. Array is full.\n");
    return n;
  }

  for (i = n; i > 0; i--)
    *(a + i) = *(a + i - 1);

  *a = element;
  n = n + 1;

  printf("Inserted %d at the beginning.\n", element);
  display(a, n);
  return n;
}

int insert_end(int *a, int n, int element) {
  if (n >= MAX) {
    printf("Cannot insert. Array is full.\n");
    return n;
  }

  *(a + n) = element;
  n = n + 1;

  printf("Inserted %d at the end.\n", element);
  display(a, n);
  return n;
}

int insert_at_position(int *a, int n, int element, int pos) {
  int i;

  if (n >= MAX) {
    printf("Cannot insert. Array is full.\n");
    return n;
  }

  if (pos < 1 || pos > n + 1) {
    printf("Cannot insert. Invalid position.\n");
    return n;
  }

  for (i = n; i >= pos; i--)
    *(a + i) = *(a + i - 1);

  *(a + pos - 1) = element;
  n = n + 1;

  printf("Inserted %d at position %d.\n", element, pos);
  display(a, n);
  return n;
}

int delete_beginning(int *a, int n) {
  int i;

  if (n == 0) {
    printf("Cannot delete. Array is empty.\n");
    return n;
  }

  printf("Deleted %d from the beginning.\n", *a);

  for (i = 0; i < n - 1; i++)
    *(a + i) = *(a + i + 1);

  n = n - 1;
  display(a, n);
  return n;
}

int delete_end(int *a, int n) {
  if (n == 0) {
    printf("Cannot delete. Array is empty.\n");
    return n;
  }

  printf("Deleted %d from the end.\n", *(a + n - 1));
  n = n - 1;
  display(a, n);
  return n;
}

int delete_at_position(int *a, int n, int pos) {
  int i;

  if (n == 0) {
    printf("Cannot delete. Array is empty.\n");
    return n;
  }

  if (pos < 1 || pos > n) {
    printf("Cannot delete. Invalid position.\n");
    return n;
  }

  printf("Deleted %d from position %d.\n", *(a + pos - 1), pos);

  for (i = pos - 1; i < n - 1; i++)
    *(a + i) = *(a + i + 1);

  n = n - 1;
  display(a, n);
  return n;
}

int linear_search_iterative(int *a, int n, int key) {
  int i;

  for (i = 0; i < n; i++) {
    if (*(a + i) == key)
      return i;
  }

  return -1;
}

int linear_search_recursive(int *a, int n, int key, int i) {
  if (i >= n)
    return -1;

  if (*(a + i) == key)
    return i;

  return linear_search_recursive(a, n, key, i + 1);
}

int main() {
  int a[MAX];
  int n, i, ch, element, pos, key, index;

  printf("===== 1D ARRAY OPERATIONS =====\n");

  do {
    printf("Enter initial number of elements (0-%d): ", MAX);
    scanf("%d", &n);
  } while (n < 0 || n > MAX);

  if (n > 0) {
    printf("Enter %d elements:\n", n);
    for (i = 0; i < n; i++) {
      printf("a[%d]: ", i);
      scanf("%d", a + i);
    }
    display(a, n);
  }

  do {
    printf("\n1.Insert at beginning\n");
    printf("2.Insert at end\n");
    printf("3.Insert at position\n");
    printf("4.Delete from beginning\n");
    printf("5.Delete from end\n");
    printf("6.Delete from position\n");
    printf("7.Linear search (iterative)\n");
    printf("8.Linear search (recursive)\n");
    printf("9.Display\n");
    printf("10.Exit\n");
    printf("Enter choice: ");
    scanf("%d", &ch);

    if (ch == 1) {
      printf("Enter element to insert: ");
      scanf("%d", &element);
      n = insert_beginning(a, n, element);
    } else if (ch == 2) {
      printf("Enter element to insert: ");
      scanf("%d", &element);
      n = insert_end(a, n, element);
    } else if (ch == 3) {
      printf("Enter element to insert: ");
      scanf("%d", &element);
      printf("Enter position (1 to %d): ", n + 1);
      scanf("%d", &pos);
      n = insert_at_position(a, n, element, pos);
    } else if (ch == 4) {
      n = delete_beginning(a, n);
    } else if (ch == 5) {
      n = delete_end(a, n);
    } else if (ch == 6) {
      printf("Enter position (1 to %d): ", n);
      scanf("%d", &pos);
      n = delete_at_position(a, n, pos);
    } else if (ch == 7) {
      if (n == 0) {
        printf("Array is empty. Cannot search.\n");
      } else {
        printf("Enter element to search: ");
        scanf("%d", &key);
        index = linear_search_iterative(a, n, key);
        if (index == -1)
          printf("Element %d not found.\n", key);
        else
          printf("Element %d found at index %d (position %d).\n", key, index, index + 1);
      }
    } else if (ch == 8) {
      if (n == 0) {
        printf("Array is empty. Cannot search.\n");
      } else {
        printf("Enter element to search: ");
        scanf("%d", &key);
        index = linear_search_recursive(a, n, key, 0);
        if (index == -1)
          printf("Element %d not found.\n", key);
        else
          printf("Element %d found at index %d (position %d).\n", key, index, index + 1);
      }
    } else if (ch == 9) {
      display(a, n);
    }
  } while (ch != 10);

  return 0;
}

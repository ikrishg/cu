#include <stdio.h>
#include <stdlib.h>

struct Node {
  int data;
  struct Node *next;
};

struct Node *create_node(int data) {
  struct Node *node;

  node = (struct Node *)malloc(sizeof(struct Node));
  if (node == NULL) {
    printf("Memory allocation failed.\n");
    return NULL;
  }

  node->data = data;
  node->next = NULL;
  return node;
}

struct Node *insert_beginning(struct Node *head, int data) {
  struct Node *node;

  node = create_node(data);
  if (node == NULL)
    return head;

  node->next = head;
  head = node;

  printf("Inserted %d at the beginning.\n", data);
  return head;
}

struct Node *insert_end(struct Node *head, int data) {
  struct Node *node, *temp;

  node = create_node(data);
  if (node == NULL)
    return head;

  if (head == NULL) {
    head = node;
  } else {
    temp = head;
    while (temp->next != NULL)
      temp = temp->next;
    temp->next = node;
  }

  printf("Inserted %d at the end.\n", data);
  return head;
}

void traverse_iterative(struct Node *head) {
  struct Node *temp;

  if (head == NULL) {
    printf("List is empty.\n");
    return;
  }

  printf("\n----- List (iterative) -----\n");
  temp = head;
  while (temp != NULL) {
    printf("%d ", temp->data);
    temp = temp->next;
  }
  printf("\n");
}

void traverse_recursive(struct Node *head) {
  if (head == NULL)
    return;

  printf("%d ", head->data);
  traverse_recursive(head->next);
}

int main() {
  struct Node *head = NULL;
  int n, i, ch, data;

  printf("===== SINGLY LINKED LIST =====\n");

  do {
    printf("Enter initial number of elements (0 or more): ");
    scanf("%d", &n);
  } while (n < 0);

  for (i = 0; i < n; i++) {
    printf("Enter element %d: ", i + 1);
    scanf("%d", &data);
    head = insert_end(head, data);
  }

  if (n > 0)
    traverse_iterative(head);

  do {
    printf("\n1.Insert at beginning\n");
    printf("2.Insert at end\n");
    printf("3.Traverse (iterative)\n");
    printf("4.Traverse (recursive)\n");
    printf("5.Exit\n");
    printf("Enter choice: ");
    scanf("%d", &ch);

    if (ch == 1) {
      printf("Enter element to insert: ");
      scanf("%d", &data);
      head = insert_beginning(head, data);
      traverse_iterative(head);
    } else if (ch == 2) {
      printf("Enter element to insert: ");
      scanf("%d", &data);
      head = insert_end(head, data);
      traverse_iterative(head);
    } else if (ch == 3) {
      traverse_iterative(head);
    } else if (ch == 4) {
      if (head == NULL) {
        printf("List is empty.\n");
      } else {
        printf("\n----- List (recursive) -----\n");
        traverse_recursive(head);
        printf("\n");
      }
    }
  } while (ch != 5);

  return 0;
}

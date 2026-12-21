#include <stdio.h>
#include <stdlib.h>

#define MAX 10

struct Snapshot {
  int wallet;
  int balance;
};

struct Snapshot stack[MAX];
int top = -1;

struct Node {
  struct Snapshot data;
  struct Node *next;
};

struct Node *head = NULL;

int read_snapshot(struct Snapshot *snap) {
  printf("Enter wallet id: ");
  scanf("%d", &snap->wallet);
  printf("Enter balance: ");
  scanf("%d", &snap->balance);
  if (snap->wallet <= 0) {
    printf("Wallet id must be positive.\n");
    return 0;
  }
  if (snap->balance < 0) {
    printf("Balance cannot be negative.\n");
    return 0;
  }
  return 1;
}

void push_array(struct Snapshot snap, int announce) {
  if (top >= MAX - 1) {
    printf("Stack overflow.\n");
    return;
  }

  stack[++top] = snap;
  if (announce)
    printf("Pushed wallet %d balance %d.\n", snap.wallet, snap.balance);
}

void pop_array() {
  if (top == -1) {
    printf("Stack underflow.\n");
    return;
  }

  printf("Restored wallet %d to balance %d.\n", stack[top].wallet,
         stack[top].balance);
  top--;
}

void peek_array() {
  if (top == -1) {
    printf("Stack is empty.\n");
    return;
  }

  printf("Top snapshot: wallet %d balance %d\n", stack[top].wallet,
         stack[top].balance);
}

void display_array() {
  int i;

  if (top == -1) {
    printf("Stack is empty.\n");
    return;
  }

  printf("\n----- Balance stack (top to bottom) -----\n");
  for (i = top; i >= 0; i--)
    printf("wallet %d  balance %d\n", stack[i].wallet, stack[i].balance);
}

struct Node *create_node(struct Snapshot snap) {
  struct Node *node;

  node = (struct Node *)malloc(sizeof(struct Node));
  if (node == NULL) {
    printf("Memory allocation failed.\n");
    return NULL;
  }

  node->data = snap;
  node->next = NULL;
  return node;
}

void push_list(struct Snapshot snap, int announce) {
  struct Node *node;

  node = create_node(snap);
  if (node == NULL)
    return;

  node->next = head;
  head = node;
  if (announce)
    printf("Pushed wallet %d balance %d.\n", snap.wallet, snap.balance);
}

void pop_list(int announce) {
  struct Node *temp;

  if (head == NULL) {
    if (announce)
      printf("Stack underflow.\n");
    return;
  }

  temp = head;
  if (announce)
    printf("Restored wallet %d to balance %d.\n", temp->data.wallet,
           temp->data.balance);
  head = head->next;
  free(temp);
}

void peek_list() {
  if (head == NULL) {
    printf("Stack is empty.\n");
    return;
  }

  printf("Top snapshot: wallet %d balance %d\n", head->data.wallet,
         head->data.balance);
}

void display_list() {
  struct Node *temp;

  if (head == NULL) {
    printf("Stack is empty.\n");
    return;
  }

  printf("\n----- Balance stack (top to bottom) -----\n");
  temp = head;
  while (temp != NULL) {
    printf("wallet %d  balance %d\n", temp->data.wallet, temp->data.balance);
    temp = temp->next;
  }
}

void free_stack() {
  while (head != NULL)
    pop_list(0);
}

void seed() {
  struct Snapshot a = {11, 5000};
  struct Snapshot b = {12, 1800};
  struct Snapshot c = {11, 4200};

  push_array(a, 0);
  push_array(b, 0);
  push_array(c, 0);
  push_list(a, 0);
  push_list(b, 0);
  push_list(c, 0);
}

int main() {
  int ch, impl;
  struct Snapshot snap;

  printf("===== NEXUS BALANCE STACK =====\n");
  printf("Snapshots restore the last wallet state after a failed settlement.\n");

  impl = 1;
  seed();
  display_array();

  do {
    printf("\nImplementation: %s\n", impl == 1 ? "Array" : "Linked list");
    printf("1. Push snapshot\n");
    printf("2. Pop snapshot\n");
    printf("3. Peek snapshot\n");
    printf("4. Display\n");
    printf("5. Switch implementation\n");
    printf("6. Exit\n");
    printf("Enter choice: ");
    scanf("%d", &ch);

    if (ch == 1) {
      if (read_snapshot(&snap)) {
        if (impl == 1)
          push_array(snap, 1);
        else
          push_list(snap, 1);
      }
    } else if (ch == 2) {
      if (impl == 1)
        pop_array();
      else
        pop_list(1);
    } else if (ch == 3) {
      if (impl == 1)
        peek_array();
      else
        peek_list();
    } else if (ch == 4) {
      if (impl == 1)
        display_array();
      else
        display_list();
    } else if (ch == 5) {
      impl = (impl == 1) ? 2 : 1;
    } else if (ch != 6) {
      printf("Invalid choice.\n");
    }
  } while (ch != 6);

  free_stack();
  return 0;
}

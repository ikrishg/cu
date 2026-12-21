#include <stdio.h>
#include <stdlib.h>

#define MAX 10

struct Transfer {
  int tx_id;
  int from;
  int to;
  int amount;
};

struct Transfer queue[MAX];
int front = -1;
int rear = -1;

struct Node {
  struct Transfer data;
  struct Node *next;
};

struct Node *q_front = NULL;
struct Node *q_rear = NULL;

int next_tx = 205;

int read_transfer(struct Transfer *tx) {
  printf("Enter from wallet: ");
  scanf("%d", &tx->from);
  printf("Enter to wallet: ");
  scanf("%d", &tx->to);
  printf("Enter amount: ");
  scanf("%d", &tx->amount);

  if (tx->from <= 0 || tx->to <= 0) {
    printf("Wallet ids must be positive.\n");
    return 0;
  }
  if (tx->from == tx->to) {
    printf("Cannot transfer to the same wallet.\n");
    return 0;
  }
  if (tx->amount <= 0) {
    printf("Amount must be positive.\n");
    return 0;
  }

  tx->tx_id = next_tx;
  next_tx = next_tx + 1;
  return 1;
}

void enqueue_array(struct Transfer tx, int announce) {
  if (rear >= MAX - 1) {
    printf("Queue overflow.\n");
    return;
  }

  if (front == -1)
    front = 0;

  queue[++rear] = tx;
  if (announce)
    printf("Queued tx %d: wallet %d -> %d amount %d.\n", tx.tx_id, tx.from,
           tx.to, tx.amount);
}

void dequeue_array() {
  if (front == -1 || front > rear) {
    printf("Queue underflow.\n");
    return;
  }

  printf("Settled tx %d: wallet %d -> %d amount %d.\n", queue[front].tx_id,
         queue[front].from, queue[front].to, queue[front].amount);
  front++;
  if (front > rear)
    front = rear = -1;
}

void display_array() {
  int i;

  if (front == -1 || front > rear) {
    printf("Mempool is empty.\n");
    return;
  }

  printf("\n----- Mempool (front to rear) -----\n");
  for (i = front; i <= rear; i++)
    printf("tx %d  %d -> %d  amount %d\n", queue[i].tx_id, queue[i].from,
           queue[i].to, queue[i].amount);
}

struct Node *create_node(struct Transfer tx) {
  struct Node *node;

  node = (struct Node *)malloc(sizeof(struct Node));
  if (node == NULL) {
    printf("Memory allocation failed.\n");
    return NULL;
  }

  node->data = tx;
  node->next = NULL;
  return node;
}

void enqueue_list(struct Transfer tx, int announce) {
  struct Node *node;

  node = create_node(tx);
  if (node == NULL)
    return;

  if (q_front == NULL) {
    q_front = q_rear = node;
  } else {
    q_rear->next = node;
    q_rear = node;
  }

  if (announce)
    printf("Queued tx %d: wallet %d -> %d amount %d.\n", tx.tx_id, tx.from,
           tx.to, tx.amount);
}

void dequeue_list(int announce) {
  struct Node *temp;

  if (q_front == NULL) {
    if (announce)
      printf("Queue underflow.\n");
    return;
  }

  temp = q_front;
  if (announce)
    printf("Settled tx %d: wallet %d -> %d amount %d.\n", temp->data.tx_id,
           temp->data.from, temp->data.to, temp->data.amount);
  q_front = q_front->next;
  if (q_front == NULL)
    q_rear = NULL;
  free(temp);
}

void display_list() {
  struct Node *temp;

  if (q_front == NULL) {
    printf("Mempool is empty.\n");
    return;
  }

  printf("\n----- Mempool (front to rear) -----\n");
  temp = q_front;
  while (temp != NULL) {
    printf("tx %d  %d -> %d  amount %d\n", temp->data.tx_id, temp->data.from,
           temp->data.to, temp->data.amount);
    temp = temp->next;
  }
}

void free_queue() {
  while (q_front != NULL)
    dequeue_list(0);
}

void seed() {
  struct Transfer a = {201, 11, 12, 250};
  struct Transfer b = {202, 12, 14, 80};
  struct Transfer c = {203, 14, 11, 40};
  struct Transfer d = {204, 11, 15, 15};

  enqueue_array(a, 0);
  enqueue_array(b, 0);
  enqueue_list(c, 0);
  enqueue_list(d, 0);
}

int main() {
  int ch, impl;
  struct Transfer tx;

  printf("===== NEXUS MEMPOOL =====\n");
  printf("Pending transfers settle in arrival order.\n");

  impl = 1;
  seed();
  display_array();

  do {
    printf("\nImplementation: %s\n", impl == 1 ? "Array" : "Linked list");
    printf("1. Enqueue transfer\n");
    printf("2. Dequeue transfer\n");
    printf("3. Display\n");
    printf("4. Switch implementation\n");
    printf("5. Exit\n");
    printf("Enter choice: ");
    scanf("%d", &ch);

    if (ch == 1) {
      if (read_transfer(&tx)) {
        if (impl == 1)
          enqueue_array(tx, 1);
        else
          enqueue_list(tx, 1);
      }
    } else if (ch == 2) {
      if (impl == 1)
        dequeue_array();
      else
        dequeue_list(1);
    } else if (ch == 3) {
      if (impl == 1)
        display_array();
      else
        display_list();
    } else if (ch == 4) {
      impl = (impl == 1) ? 2 : 1;
    } else if (ch != 5) {
      printf("Invalid choice.\n");
    }
  } while (ch != 5);

  free_queue();
  return 0;
}

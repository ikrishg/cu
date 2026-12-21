#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
  int height;
  int prev_hash;
  int hash;
  char miner[16];
  int tx_count;
  struct Node *next;
};

int toy_hash(int prev_hash, int height, int tx_count) {
  return prev_hash + height * 31 + tx_count;
}

struct Node *create_node(char *miner, int tx_count) {
  struct Node *node;

  node = (struct Node *)malloc(sizeof(struct Node));
  if (node == NULL) {
    printf("Memory allocation failed.\n");
    return NULL;
  }

  node->height = 0;
  node->prev_hash = 0;
  node->hash = 0;
  strcpy(node->miner, miner);
  node->tx_count = tx_count;
  node->next = NULL;
  return node;
}

int list_length(struct Node *head) {
  int count = 0;
  struct Node *temp;

  temp = head;
  while (temp != NULL) {
    count = count + 1;
    temp = temp->next;
  }

  return count;
}

void reseal(struct Node *head) {
  struct Node *temp;
  int height, prev;

  temp = head;
  height = 1;
  prev = 0;
  while (temp != NULL) {
    temp->height = height;
    temp->prev_hash = prev;
    temp->hash = toy_hash(prev, height, temp->tx_count);
    prev = temp->hash;
    height = height + 1;
    temp = temp->next;
  }
}

void display(struct Node *head) {
  struct Node *temp;

  if (head == NULL) {
    printf("Chain is empty.\n");
    return;
  }

  printf("\n----- Nexus chain -----\n");
  printf("Ht  Prev   Hash   Miner            Txs\n");
  temp = head;
  while (temp != NULL) {
    printf("%-3d %-6d %-6d %-16s %d\n", temp->height, temp->prev_hash, temp->hash,
           temp->miner, temp->tx_count);
    temp = temp->next;
  }
}

struct Node *append_block(struct Node *head, char *miner, int tx_count) {
  struct Node *node, *temp;

  node = create_node(miner, tx_count);
  if (node == NULL)
    return head;

  if (head == NULL)
    return node;

  temp = head;
  while (temp->next != NULL)
    temp = temp->next;
  temp->next = node;
  return head;
}

struct Node *delete_beginning(struct Node *head) {
  struct Node *temp;
  int height;

  if (head == NULL) {
    printf("Cannot roll back. Chain is empty.\n");
    return head;
  }

  temp = head;
  height = temp->height;
  head = head->next;
  free(temp);
  reseal(head);

  printf("Dropped genesis block at height %d.\n", height);
  display(head);
  return head;
}

struct Node *delete_end(struct Node *head) {
  struct Node *temp, *prev;
  int height;

  if (head == NULL) {
    printf("Cannot roll back. Chain is empty.\n");
    return head;
  }

  if (head->next == NULL) {
    height = head->height;
    free(head);
    head = NULL;
    printf("Dropped tip block at height %d.\n", height);
    display(head);
    return head;
  }

  prev = NULL;
  temp = head;
  while (temp->next != NULL) {
    prev = temp;
    temp = temp->next;
  }

  height = temp->height;
  prev->next = NULL;
  free(temp);
  reseal(head);

  printf("Dropped tip block at height %d.\n", height);
  display(head);
  return head;
}

struct Node *delete_at_position(struct Node *head, int pos) {
  struct Node *temp, *prev;
  int i, height, len;

  if (head == NULL) {
    printf("Cannot roll back. Chain is empty.\n");
    return head;
  }

  len = list_length(head);
  if (pos < 1 || pos > len) {
    printf("Cannot roll back. Invalid height.\n");
    return head;
  }

  if (pos == 1)
    return delete_beginning(head);

  prev = head;
  for (i = 1; i < pos - 1; i++)
    prev = prev->next;

  temp = prev->next;
  height = temp->height;
  prev->next = temp->next;
  free(temp);
  reseal(head);

  printf("Dropped block at height %d.\n", height);
  display(head);
  return head;
}

void free_list(struct Node *head) {
  struct Node *temp;

  while (head != NULL) {
    temp = head;
    head = head->next;
    free(temp);
  }
}

int main() {
  struct Node *head;
  int ch, pos;

  printf("===== NEXUS CHAIN ROLLBACK =====\n");
  printf("Unlink a block, free it, then reseal the remaining chain.\n");

  head = NULL;
  head = append_block(head, "NEXUS", 0);
  head = append_block(head, "ARYA", 3);
  head = append_block(head, "KIAN", 2);
  head = append_block(head, "MEER", 4);
  reseal(head);
  display(head);

  do {
    printf("\n1.Delete from beginning\n");
    printf("2.Delete from end\n");
    printf("3.Delete at height\n");
    printf("4.Display\n");
    printf("5.Exit\n");
    printf("Enter choice: ");
    scanf("%d", &ch);

    if (ch == 1) {
      head = delete_beginning(head);
    } else if (ch == 2) {
      head = delete_end(head);
    } else if (ch == 3) {
      printf("Enter height: ");
      scanf("%d", &pos);
      head = delete_at_position(head, pos);
    } else if (ch == 4) {
      display(head);
    } else if (ch != 5) {
      printf("Invalid choice.\n");
    }
  } while (ch != 5);

  free_list(head);
  return 0;
}

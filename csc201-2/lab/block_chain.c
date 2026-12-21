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

int read_block(char *miner, int *tx_count) {
  printf("Enter miner: ");
  scanf("%15s", miner);
  printf("Enter transaction count: ");
  scanf("%d", tx_count);
  if (*tx_count < 0) {
    printf("Transaction count cannot be negative.\n");
    return 0;
  }
  return 1;
}

struct Node *insert_beginning(struct Node *head, char *miner, int tx_count) {
  struct Node *node;

  node = create_node(miner, tx_count);
  if (node == NULL)
    return head;

  node->next = head;
  head = node;
  reseal(head);

  printf("Inserted a new genesis candidate at the front of the chain.\n");
  display(head);
  return head;
}

struct Node *insert_end(struct Node *head, char *miner, int tx_count) {
  struct Node *node, *temp;

  node = create_node(miner, tx_count);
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

  reseal(head);
  printf("Appended a block mined by %s.\n", miner);
  display(head);
  return head;
}

struct Node *insert_at_position(struct Node *head, char *miner, int tx_count,
                               int pos) {
  struct Node *node, *temp;
  int i, len;

  len = list_length(head);
  if (pos < 1 || pos > len + 1) {
    printf("Cannot insert. Invalid height.\n");
    return head;
  }

  if (pos == 1)
    return insert_beginning(head, miner, tx_count);

  node = create_node(miner, tx_count);
  if (node == NULL)
    return head;

  temp = head;
  for (i = 1; i < pos - 1; i++)
    temp = temp->next;

  node->next = temp->next;
  temp->next = node;
  reseal(head);

  printf("Inserted a block at height %d.\n", pos);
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

struct Node *append_silent(struct Node *head, char *miner, int tx_count) {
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

struct Node *seed_chain(void) {
  struct Node *head;

  head = NULL;
  head = append_silent(head, "NEXUS", 0);
  head = append_silent(head, "ARYA", 3);
  head = append_silent(head, "KIAN", 2);
  reseal(head);
  display(head);
  return head;
}

int main() {
  struct Node *head;
  int ch, tx_count, pos;
  char miner[16];

  printf("===== NEXUS BLOCKCHAIN =====\n");
  printf("Each block points at the next. Inserts reseal height and hashes.\n");

  head = seed_chain();

  do {
    printf("\n1.Insert at beginning\n");
    printf("2.Insert at end\n");
    printf("3.Insert at height\n");
    printf("4.Display\n");
    printf("5.Exit\n");
    printf("Enter choice: ");
    scanf("%d", &ch);

    if (ch == 1) {
      if (read_block(miner, &tx_count))
        head = insert_beginning(head, miner, tx_count);
    } else if (ch == 2) {
      if (read_block(miner, &tx_count))
        head = insert_end(head, miner, tx_count);
    } else if (ch == 3) {
      if (read_block(miner, &tx_count)) {
        printf("Enter height: ");
        scanf("%d", &pos);
        head = insert_at_position(head, miner, tx_count, pos);
      }
    } else if (ch == 4) {
      display(head);
    } else if (ch != 5) {
      printf("Invalid choice.\n");
    }
  } while (ch != 5);

  free_list(head);
  return 0;
}

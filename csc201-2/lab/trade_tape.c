#include <stdio.h>
#include <string.h>

#define MAX 50

struct Trade {
  int id;
  char ticker[8];
  int qty;
  int price;
};

void display(struct Trade *tape, int n) {
  int i;

  if (n == 0) {
    printf("Trade tape is empty.\n");
    return;
  }

  printf("\n----- Trade tape -----\n");
  printf("Pos  ID    Ticker  Qty    Price\n");
  for (i = 0; i < n; i++) {
    printf("%-4d %-5d %-7s %-6d %d\n", i + 1, (tape + i)->id, (tape + i)->ticker,
           (tape + i)->qty, (tape + i)->price);
  }
}

int find_id(struct Trade *tape, int n, int id) {
  int i;

  for (i = 0; i < n; i++) {
    if ((tape + i)->id == id)
      return i;
  }

  return -1;
}

int read_trade(struct Trade *tape, int n, struct Trade *trade) {
  printf("Enter trade id: ");
  scanf("%d", &trade->id);
  if (trade->id <= 0) {
    printf("Trade id must be positive.\n");
    return 0;
  }
  if (find_id(tape, n, trade->id) != -1) {
    printf("Trade id %d is already on the tape.\n", trade->id);
    return 0;
  }

  printf("Enter ticker: ");
  scanf("%7s", trade->ticker);
  printf("Enter quantity: ");
  scanf("%d", &trade->qty);
  printf("Enter price: ");
  scanf("%d", &trade->price);

  if (trade->qty <= 0 || trade->price <= 0) {
    printf("Quantity and price must be positive.\n");
    return 0;
  }

  return 1;
}

int insert_beginning(struct Trade *tape, int n, struct Trade trade) {
  int i;

  if (n >= MAX) {
    printf("Cannot insert. Trade tape is full.\n");
    return n;
  }

  for (i = n; i > 0; i--)
    *(tape + i) = *(tape + i - 1);

  *tape = trade;
  n = n + 1;

  printf("Posted trade %d at the front of the tape.\n", trade.id);
  display(tape, n);
  return n;
}

int insert_end(struct Trade *tape, int n, struct Trade trade) {
  if (n >= MAX) {
    printf("Cannot insert. Trade tape is full.\n");
    return n;
  }

  *(tape + n) = trade;
  n = n + 1;

  printf("Posted trade %d at the end of the tape.\n", trade.id);
  display(tape, n);
  return n;
}

int insert_at_position(struct Trade *tape, int n, struct Trade trade, int pos) {
  int i;

  if (n >= MAX) {
    printf("Cannot insert. Trade tape is full.\n");
    return n;
  }

  if (pos < 1 || pos > n + 1) {
    printf("Cannot insert. Invalid position.\n");
    return n;
  }

  for (i = n; i >= pos; i--)
    *(tape + i) = *(tape + i - 1);

  *(tape + pos - 1) = trade;
  n = n + 1;

  printf("Posted trade %d at position %d.\n", trade.id, pos);
  display(tape, n);
  return n;
}

int delete_beginning(struct Trade *tape, int n) {
  int i;

  if (n == 0) {
    printf("Cannot delete. Trade tape is empty.\n");
    return n;
  }

  printf("Dropped trade %d from the front of the tape.\n", tape->id);

  for (i = 0; i < n - 1; i++)
    *(tape + i) = *(tape + i + 1);

  n = n - 1;
  display(tape, n);
  return n;
}

int delete_end(struct Trade *tape, int n) {
  if (n == 0) {
    printf("Cannot delete. Trade tape is empty.\n");
    return n;
  }

  printf("Dropped trade %d from the end of the tape.\n", (tape + n - 1)->id);
  n = n - 1;
  display(tape, n);
  return n;
}

int delete_at_position(struct Trade *tape, int n, int pos) {
  int i;

  if (n == 0) {
    printf("Cannot delete. Trade tape is empty.\n");
    return n;
  }

  if (pos < 1 || pos > n) {
    printf("Cannot delete. Invalid position.\n");
    return n;
  }

  printf("Dropped trade %d from position %d.\n", (tape + pos - 1)->id, pos);

  for (i = pos - 1; i < n - 1; i++)
    *(tape + i) = *(tape + i + 1);

  n = n - 1;
  display(tape, n);
  return n;
}

int linear_search_iterative(struct Trade *tape, int n, int key) {
  int i;

  for (i = 0; i < n; i++) {
    if ((tape + i)->id == key)
      return i;
  }

  return -1;
}

int linear_search_recursive(struct Trade *tape, int n, int key, int i) {
  if (i >= n)
    return -1;

  if ((tape + i)->id == key)
    return i;

  return linear_search_recursive(tape, n, key, i + 1);
}

void print_hit(struct Trade *tape, int index) {
  printf("Trade %d found at index %d (position %d): %s qty %d @ %d\n",
         (tape + index)->id, index, index + 1, (tape + index)->ticker,
         (tape + index)->qty, (tape + index)->price);
}

void seed(struct Trade *tape, int *n) {
  tape[0] = (struct Trade){101, "BTC", 2, 64000};
  tape[1] = (struct Trade){102, "ETH", 5, 3200};
  tape[2] = (struct Trade){103, "SOL", 20, 140};
  tape[3] = (struct Trade){104, "XRP", 100, 2};
  *n = 4;
}

int main() {
  struct Trade tape[MAX];
  struct Trade trade;
  int n, ch, pos, key, index;

  printf("===== NEXUS TRADE TAPE =====\n");
  printf("Live fills sit in a contiguous tape. Insert and delete shift records.\n");

  seed(tape, &n);
  display(tape, n);

  do {
    printf("\n1.Insert at beginning\n");
    printf("2.Insert at end\n");
    printf("3.Insert at position\n");
    printf("4.Delete from beginning\n");
    printf("5.Delete from end\n");
    printf("6.Delete from position\n");
    printf("7.Linear search by trade id (iterative)\n");
    printf("8.Linear search by trade id (recursive)\n");
    printf("9.Display\n");
    printf("10.Exit\n");
    printf("Enter choice: ");
    scanf("%d", &ch);

    if (ch == 1) {
      if (read_trade(tape, n, &trade))
        n = insert_beginning(tape, n, trade);
    } else if (ch == 2) {
      if (read_trade(tape, n, &trade))
        n = insert_end(tape, n, trade);
    } else if (ch == 3) {
      if (read_trade(tape, n, &trade)) {
        printf("Enter position (1 to %d): ", n + 1);
        scanf("%d", &pos);
        n = insert_at_position(tape, n, trade, pos);
      }
    } else if (ch == 4) {
      n = delete_beginning(tape, n);
    } else if (ch == 5) {
      n = delete_end(tape, n);
    } else if (ch == 6) {
      printf("Enter position (1 to %d): ", n);
      scanf("%d", &pos);
      n = delete_at_position(tape, n, pos);
    } else if (ch == 7) {
      if (n == 0) {
        printf("Trade tape is empty. Cannot search.\n");
      } else {
        printf("Enter trade id to search: ");
        scanf("%d", &key);
        index = linear_search_iterative(tape, n, key);
        if (index == -1)
          printf("Trade %d not found.\n", key);
        else
          print_hit(tape, index);
      }
    } else if (ch == 8) {
      if (n == 0) {
        printf("Trade tape is empty. Cannot search.\n");
      } else {
        printf("Enter trade id to search: ");
        scanf("%d", &key);
        index = linear_search_recursive(tape, n, key, 0);
        if (index == -1)
          printf("Trade %d not found.\n", key);
        else
          print_hit(tape, index);
      }
    } else if (ch == 9) {
      display(tape, n);
    } else if (ch != 10) {
      printf("Invalid choice.\n");
    }
  } while (ch != 10);

  return 0;
}

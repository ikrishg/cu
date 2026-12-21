#include <stdio.h>
#include <string.h>

#define MAX 50

struct Token {
  char ticker[8];
  int price;
};

void display(struct Token *book, int n) {
  int i;

  if (n == 0) {
    printf("Price table is empty.\n");
    return;
  }

  printf("\n----- Token prices -----\n");
  printf("Pos  Ticker  Price\n");
  for (i = 0; i < n; i++)
    printf("%-4d %-7s %d\n", i + 1, (book + i)->ticker, (book + i)->price);
}

int find_ticker(struct Token *book, int n, char *ticker) {
  int i;

  for (i = 0; i < n; i++) {
    if (strcmp((book + i)->ticker, ticker) == 0)
      return i;
  }

  return -1;
}

void bubble_sort(struct Token *book, int n) {
  int i, j, swapped;
  struct Token temp;

  if (n == 0) {
    printf("Price table is empty. Cannot sort.\n");
    return;
  }

  for (i = 0; i < n - 1; i++) {
    swapped = 0;
    for (j = 0; j < n - i - 1; j++) {
      if ((book + j)->price > (book + j + 1)->price) {
        temp = *(book + j);
        *(book + j) = *(book + j + 1);
        *(book + j + 1) = temp;
        swapped = 1;
      }
    }
    if (swapped == 0)
      break;
  }

  printf("Tokens sorted by last price, ascending.\n");
  display(book, n);
}

int is_sorted(struct Token *book, int n) {
  int i;

  for (i = 0; i < n - 1; i++) {
    if ((book + i)->price > (book + i + 1)->price)
      return 0;
  }

  return 1;
}

int binary_search_iterative(struct Token *book, int n, int key) {
  int low, high, mid;

  low = 0;
  high = n - 1;

  while (low <= high) {
    mid = (low + high) / 2;

    if ((book + mid)->price == key)
      return mid;
    else if (key < (book + mid)->price)
      high = mid - 1;
    else
      low = mid + 1;
  }

  return -1;
}

int binary_search_recursive(struct Token *book, int low, int high, int key) {
  int mid;

  if (low > high)
    return -1;

  mid = (low + high) / 2;

  if ((book + mid)->price == key)
    return mid;
  else if (key < (book + mid)->price)
    return binary_search_recursive(book, low, mid - 1, key);
  else
    return binary_search_recursive(book, mid + 1, high, key);
}

void print_hit(struct Token *book, int index) {
  printf("Price %d found at index %d (position %d): %s\n", (book + index)->price,
         index, index + 1, (book + index)->ticker);
}

void seed(struct Token *book, int *n) {
  strcpy(book[0].ticker, "BTC");
  book[0].price = 10;
  strcpy(book[1].ticker, "ETH");
  book[1].price = 20;
  strcpy(book[2].ticker, "SOL");
  book[2].price = 20;
  strcpy(book[3].ticker, "ADA");
  book[3].price = 20;
  strcpy(book[4].ticker, "XRP");
  book[4].price = 30;
  *n = 5;
}

int main() {
  struct Token book[MAX];
  struct Token token;
  int n, ch, key, index;

  printf("===== NEXUS TOKEN PRICES =====\n");
  printf("Last prices are sorted before a binary search can run.\n");

  seed(book, &n);
  display(book, n);

  do {
    printf("\n1.Display\n");
    printf("2.Add token\n");
    printf("3.Bubble sort by price\n");
    printf("4.Binary search by price (iterative)\n");
    printf("5.Binary search by price (recursive)\n");
    printf("6.Exit\n");
    printf("Enter choice: ");
    scanf("%d", &ch);

    if (ch == 1) {
      display(book, n);
    } else if (ch == 2) {
      if (n >= MAX) {
        printf("Cannot add. Price table is full.\n");
      } else {
        printf("Enter ticker: ");
        scanf("%7s", token.ticker);
        printf("Enter last price: ");
        scanf("%d", &token.price);
        if (token.price <= 0) {
          printf("Price must be positive.\n");
        } else if (find_ticker(book, n, token.ticker) != -1) {
          printf("Ticker %s is already listed.\n", token.ticker);
        } else {
          *(book + n) = token;
          n = n + 1;
          printf("Listed %s at %d. Sort again before binary search.\n",
                 token.ticker, token.price);
          display(book, n);
        }
      }
    } else if (ch == 3) {
      bubble_sort(book, n);
    } else if (ch == 4) {
      if (n == 0) {
        printf("Price table is empty. Cannot search.\n");
      } else if (!is_sorted(book, n)) {
        printf("Table is not sorted. Sort first (option 3).\n");
      } else {
        printf("Enter price to search: ");
        scanf("%d", &key);
        index = binary_search_iterative(book, n, key);
        if (index == -1)
          printf("Price %d not found.\n", key);
        else
          print_hit(book, index);
      }
    } else if (ch == 5) {
      if (n == 0) {
        printf("Price table is empty. Cannot search.\n");
      } else if (!is_sorted(book, n)) {
        printf("Table is not sorted. Sort first (option 3).\n");
      } else {
        printf("Enter price to search: ");
        scanf("%d", &key);
        index = binary_search_recursive(book, 0, n - 1, key);
        if (index == -1)
          printf("Price %d not found.\n", key);
        else
          print_hit(book, index);
      }
    } else if (ch != 6) {
      printf("Invalid choice.\n");
    }
  } while (ch != 6);

  return 0;
}

print("===== LIBRARY CATALOGUE =====")
catalogue = [
  "Clean Code",
  "Python Crash Course",
  "Algorithms",
  "Operating Systems",
  "Clean Code",
]

running = True
while running:
  print()
  print("----- Menu -----")
  print("1. View Catalogue")
  print("2. Inspect & Slice Shelf")
  print("3. Add Books")
  print("4. Search & Count Book")
  print("5. Update Book Title")
  print("6. Remove Book")
  print("7. Sort / Reverse Catalogue")
  print("8. Clear Catalogue")
  print("9. Exit")
  choice = int(input("Enter choice: "))

  if choice == 1:
    total = len(catalogue)
    print()
    print("Total Books :", total)
    if total == 0:
      print("Catalogue is empty.")
    else:
      print("First Book  :", catalogue[0])
      print("Last Book   :", catalogue[-1])
      print("------------------------------")
      for i in range(total):
        print(i, ":", catalogue[i])

  elif choice == 2:
    if len(catalogue) == 0:
      print("Catalogue is empty.")
    else:
      pos = int(input("Enter positive index: "))
      if 0 <= pos < len(catalogue):
        print("At index", pos, ":", catalogue[pos])
      else:
        print("Index out of range.")

      neg = int(input("Enter negative index (e.g. -1): "))
      if -len(catalogue) <= neg < 0:
        print("At index", neg, ":", catalogue[neg])
      else:
        print("Negative index out of range.")

      start = int(input("Slice start index: "))
      end = int(input("Slice end index: "))
      print("Shelf Slice :", catalogue[start:end])

  elif choice == 3:
    print("1. Append single book")
    print("2. Insert at position")
    print("3. Extend with multiple books")
    print("4. Merge new shipment (+)")
    sub = int(input("Choose add method: "))

    if sub == 1:
      title = input("Enter book title: ")
      catalogue.append(title)
      print("Appended :", title)
    elif sub == 2:
      pos = int(input("Enter position: "))
      title = input("Enter book title: ")
      catalogue.insert(pos, title)
      print("Inserted :", title, "at", pos)
    elif sub == 3:
      raw = input("Enter book titles separated by commas: ")
      batch = [b.strip() for b in raw.split(",") if b.strip()]
      catalogue.extend(batch)
      print("Extended by", len(batch), "books.")
    elif sub == 4:
      raw = input("Enter shipment titles separated by commas: ")
      shipment = [b.strip() for b in raw.split(",") if b.strip()]
      catalogue = catalogue + shipment
      print("Merged shipment. Total Books :", len(catalogue))
    else:
      print("Invalid option.")

  elif choice == 4:
    title = input("Enter book title to search: ")
    if title in catalogue:
      first_pos = catalogue.index(title)
      copies = catalogue.count(title)
      print("Status      : Available")
      print("First Index :", first_pos)
      print("Copies      :", copies)
    else:
      print("Status : Not found in catalogue.")

  elif choice == 5:
    if len(catalogue) == 0:
      print("Catalogue is empty.")
    else:
      idx = int(input("Enter index to update: "))
      if 0 <= idx < len(catalogue):
        old_title = catalogue[idx]
        new_title = input("Enter new title: ")
        catalogue[idx] = new_title
        print("Updated :", old_title, "->", new_title)
      else:
        print("Index out of range.")

  elif choice == 6:
    if len(catalogue) == 0:
      print("Catalogue is empty.")
    else:
      print("1. Remove by title (remove)")
      print("2. Pop by index (pop)")
      print("3. Delete by index (del)")
      sub = int(input("Choose remove method: "))

      if sub == 1:
        title = input("Enter book title to remove: ")
        if title in catalogue:
          catalogue.remove(title)
          print("Removed :", title)
        else:
          print("Book not found.")
      elif sub == 2:
        idx = int(input("Enter index to pop: "))
        if 0 <= idx < len(catalogue):
          removed = catalogue.pop(idx)
          print("Popped :", removed)
        else:
          print("Index out of range.")
      elif sub == 3:
        idx = int(input("Enter index to delete: "))
        if 0 <= idx < len(catalogue):
          removed = catalogue[idx]
          del catalogue[idx]
          print("Deleted :", removed)
        else:
          print("Index out of range.")
      else:
        print("Invalid option.")

  elif choice == 7:
    print("1. Sort A-Z")
    print("2. Sort Z-A")
    print("3. Reverse order")
    sub = int(input("Choose order: "))

    if sub == 1:
      catalogue.sort()
      print("Sorted A-Z.")
    elif sub == 2:
      catalogue.sort(reverse=True)
      print("Sorted Z-A.")
    elif sub == 3:
      catalogue.reverse()
      print("Reversed catalogue.")
    else:
      print("Invalid option.")

  elif choice == 8:
    catalogue.clear()
    print("Catalogue cleared. Total Books :", len(catalogue))

  elif choice == 9:
    running = False
    print()
    print("===== CATALOGUE SUMMARY =====")
    print("Total Books :", len(catalogue))
    if len(catalogue) > 0:
      print("First Book  :", catalogue[0])
      print("Last Book   :", catalogue[-1])
    print("=============================")

  else:
    print("Invalid choice. Enter 1 to 9.")

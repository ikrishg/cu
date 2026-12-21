print("===== LIBRARY ARCHIVE =====")

# Initial tuples: catalogue titles, numeric fines, and nested mixed-type records
titles = (
  "Clean Code",
  "Python Crash Course",
  "Algorithms",
  "Operating Systems",
  "Clean Code",
)
fines = (10.0, 25.0, 5.0, 40.0, 15.0)
records = (
  ("BK101", "Clean Code", 450.0, True),
  ("BK102", "Python Crash Course", 520.0, True),
  ("BK103", "Algorithms", 680.0, False),
)

running = True
while running:
  print()
  print("----- Menu -----")
  print("1. View Archive")
  print("2. Inspect & Slice Titles")
  print("3. Search & Count Title")
  print("4. Fine Stats & Sorted View")
  print("5. Add & Repeat Entries")
  print("6. Pack / Unpack Book Record")
  print("7. Update Title (Immutability Demo)")
  print("8. Exit")
  choice = int(input("Enter choice: "))

  if choice == 1:
    total = len(titles)
    print()
    print("Total Titles :", total)
    print("First Title  :", titles[0])
    print("Last Title   :", titles[-1])
    print("------------------------------")
    for i in range(total):
      print(i, ":", titles[i])

    print("------------------------------")
    print("Archive Records (while loop):")
    idx = 0
    while idx < len(records):
      print(records[idx][0], "|", records[idx][1], "|", records[idx][2], "| Available:", records[idx][3])
      idx = idx + 1

  elif choice == 2:
    pos = int(input("Enter positive index: "))
    if 0 <= pos < len(titles):
      print("At index", pos, ":", titles[pos])
    else:
      print("Index out of range.")

    neg = int(input("Enter negative index (e.g. -1): "))
    if -len(titles) <= neg < 0:
      print("At index", neg, ":", titles[neg])
    else:
      print("Negative index out of range.")

    start = int(input("Slice start index: "))
    end = int(input("Slice end index: "))
    print("Title Slice :", titles[start:end])

  elif choice == 3:
    query = input("Enter book title to search: ")
    if query in titles:
      print("Status      : Available")
      print("First Index :", titles.index(query))
      print("Copies      :", titles.count(query))
    else:
      print("Status : Not found in archive.")

  elif choice == 4:
    print()
    print("Fines Tuple :", fines)
    print("Count       :", len(fines))
    print("Min Fine    :", min(fines))
    print("Max Fine    :", max(fines))
    print("Total Fine  :", sum(fines))
    print("Sorted Asc  :", sorted(fines))
    print("Sorted Desc :", sorted(fines, reverse=True))

  elif choice == 5:
    raw = input("Enter new titles separated by commas: ")
    new_list = [b.strip() for b in raw.split(",") if b.strip()]
    new_tuple = tuple(new_list)
    titles = titles + new_tuple
    print("Merged. Total Titles :", len(titles))

    tag = input("Enter shelf tag to repeat: ")
    times = int(input("Repeat how many times: "))
    repeated = (tag,) * times
    print("Repeated Tags :", repeated)

  elif choice == 6:
    code = input("Enter book code: ")
    name = input("Enter book title: ")
    price = float(input("Enter book price: "))
    avail = input("Available? (yes/no): ").lower() == "yes"

    # Tuple packing (mixed data types)
    packed = code, name, price, avail
    records = records + (packed,)

    # Tuple unpacking
    b_code, b_name, b_price, b_avail = packed
    print("Packed Record :", packed)
    print("Unpacked      :", b_code, "-", b_name, "-", b_price, "- Available:", b_avail)
    print("Nested Access :", records[-1][1], "(last record title)")

  elif choice == 7:
    idx = int(input("Enter title index to update: "))
    if 0 <= idx < len(titles):
      new_title = input("Enter replacement title: ")
      try:
        titles[idx] = new_title
      except TypeError as err:
        print("Immutability Error :", err)
        temp_list = list(titles)
        temp_list[idx] = new_title
        titles = tuple(temp_list)
        print("Updated via list() -> tuple() :", titles[idx])
    else:
      print("Index out of range.")

  elif choice == 8:
    running = False
    print()
    print("===== ARCHIVE SUMMARY =====")
    print("Total Titles  :", len(titles))
    print("Total Records :", len(records))
    print("Total Fines   :", sum(fines))
    print("===========================")

  else:
    print("Invalid choice. Enter 1 to 8.")

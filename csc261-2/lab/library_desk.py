print("===== LIBRARY DESK =====")
member_name = input("Enter member name: ")
member_type = input("Enter member type (student/faculty/guest): ").lower()
books_issued = int(input("Enter books currently issued: "))
outstanding_fine = float(input("Enter outstanding fine: "))

running = True
while running:
  print()
  print("----- Menu -----")
  print("1. Issue Book")
  print("2. Return Book (Fine Calculator)")
  print("3. Check Issue Eligibility")
  print("4. Membership Benefits")
  print("5. Exit")
  choice = int(input("Enter choice: "))

  match choice:
    case 1:
      book_name = input("Enter book name: ")
      max_books = 3
      if member_type == "faculty":
        max_books = 5
      elif member_type == "guest":
        max_books = 1

      if books_issued < max_books:
        if outstanding_fine == 0:
          books_issued = books_issued + 1
          print("Issued :", book_name)
          print("Books issued now :", books_issued)
        else:
          print("Cannot issue. Clear outstanding fine first.")
          print("Outstanding Fine :", outstanding_fine)
      else:
        print("Cannot issue. Limit reached for", member_type)
        print("Limit :", max_books)

    case 2:
      book_name = input("Enter returned book name: ")
      overdue_days = int(input("Enter overdue days: "))

      if overdue_days <= 0:
        fine = 0.0
        print("Returned on time. No fine.")
      else:
        if overdue_days <= 7:
          rate = 2.0
          slab = "1-7 days"
        elif overdue_days <= 14:
          rate = 5.0
          slab = "8-14 days"
        else:
          rate = 10.0
          slab = "15+ days"

        fine = overdue_days * rate
        discount = 0.0
        if member_type == "student":
          if fine >= 20:
            discount = fine * 10 / 100

        fine = fine - discount
        outstanding_fine = outstanding_fine + fine

        print("Book     :", book_name)
        print("Overdue  :", overdue_days, "days")
        print("Slab     :", slab)
        print("Rate     :", rate)
        print("Discount :", discount)
        print("Fine     :", fine)
        print("Outstanding Fine :", outstanding_fine)

    case 3:
      if outstanding_fine > 0:
        print("Not eligible. Outstanding fine must be cleared.")
        print("Outstanding Fine :", outstanding_fine)
      else:
        if member_type == "faculty":
          limit = 5
        elif member_type == "student":
          limit = 3
        else:
          limit = 1

        slots_left = limit - books_issued
        if slots_left > 0:
          print("Eligible to issue more books.")
          print("Slots left :", slots_left)
        else:
          print("Not eligible. Book limit already reached.")
          print("Limit :", limit)

    case 4:
      match member_type:
        case "student":
          print("Student : 3 books, 10% fine discount if fine >= 20")
        case "faculty":
          print("Faculty : 5 books, no fine discount")
        case "guest":
          print("Guest   : 1 book, no fine discount")
        case _:
          print("Unknown member type.")

    case 5:
      running = False
      print()
      print("===== SESSION SUMMARY =====")
      print("Member Name      :", member_name)
      print("Member Type      :", member_type)
      print("Books Issued     :", books_issued)
      print("Outstanding Fine :", outstanding_fine)
      print("===========================")

    case _:
      print("Invalid choice. Enter 1 to 5.")

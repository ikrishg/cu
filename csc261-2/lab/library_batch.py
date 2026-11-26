print("===== LIBRARY BATCH DESK =====")
member_name = input("Enter member name: ")
member_type = input("Enter member type (student/faculty/guest): ").lower()

book_names = []
overdue_days_list = []
fines = []
total_fine = 0.0

n = int(input("Enter number of books to process: "))

for i in range(n):
  print()
  print("Book", i + 1, "of", n)
  book_name = input("Enter book name (or STOP to end early): ")

  if book_name.upper() == "STOP":
    print("Batch stopped early.")
    break

  overdue_days = int(input("Enter overdue days: "))

  if overdue_days <= 0:
    print("On time or invalid. Skipping fine.")
    continue

  if overdue_days <= 7:
    rate = 2.0
  elif overdue_days <= 14:
    rate = 5.0
  else:
    rate = 10.0

  fine = overdue_days * rate

  if member_type == "student":
    if fine >= 20:
      fine = fine - fine * 10 / 100
  elif member_type == "faculty":
    fine = fine
  else:
    pass

  book_names.append(book_name)
  overdue_days_list.append(overdue_days)
  fines.append(fine)
  total_fine = total_fine + fine

  if total_fine >= 200:
    print("Fine cap reached (200). Stopping batch.")
    break

print()
print("===== OVERDUE REPORT =====")
print("Member Name :", member_name)
print("Member Type :", member_type)
print("------------------------------")

count = len(book_names)
if count == 0:
  print("No overdue books processed.")
else:
  for i in range(count):
    print("Book  :", book_names[i])
    print("Days  :", overdue_days_list[i])
    print("Fine  :", fines[i])
    print("------------------------------")

print("Total Fine  :", total_fine)
print("==============================")

print()
print("----- Fine Grid (days x rate) -----")
rates = [2, 5, 10]
for day in range(1, 4):
  for rate in rates:
    print("Day", day, "* Rate", rate, "=", day * rate, end="  |  ")
  print()

print()
paid = 0.0
while total_fine > 0:
  print("Outstanding Fine :", total_fine - paid)
  amount = float(input("Enter payment amount (0 to quit): "))

  if amount == 0:
    print("Payment stopped.")
    break

  if amount < 0:
    print("Negative amount ignored.")
    continue

  paid = paid + amount
  if paid >= total_fine:
    print("Fine cleared. Change :", paid - total_fine)
    break

print()
print("===== SESSION SUMMARY =====")
print("Member Name :", member_name)
print("Books Fined :", count)
print("Total Fine  :", total_fine)
print("Amount Paid :", paid)
print("Balance     :", max(total_fine - paid, 0))
print("===========================")

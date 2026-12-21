# STA102-2 Lab Assignment 5 — Loops and Branching
# Register No.: 2640227

cat("===== 1. Student grade (if–else if–else) =====\n")
grade_mark <- function(marks) {
  if (marks < 0 || marks > 100) {
    "Invalid"
  } else if (marks >= 90) {
    "A+"
  } else if (marks >= 80) {
    "A"
  } else if (marks >= 70) {
    "B"
  } else if (marks >= 60) {
    "C"
  } else if (marks >= 50) {
    "D"
  } else {
    "Needs improvement"
  }
}

test_marks <- c(95, 80, 49, 105)
for (m in test_marks) {
  g <- grade_mark(m)
  if (g == "Invalid") {
    cat("Marks", m, ": invalid (outside 0–100)\n")
  } else {
    cat("Marks", m, ": Grade", g, "\n")
  }
}
cat("Order matters: check high bands first so 95 is A+, not A or B.\n")

cat("\n===== 2. Electricity bill (progressive slabs) =====\n")
electricity_bill <- function(units) {
  if (units <= 100) {
    energy <- units * 2
  } else if (units <= 200) {
    energy <- 100 * 2 + (units - 100) * 3
  } else {
    energy <- 100 * 2 + 100 * 3 + (units - 200) * 5
  }
  energy + 50
}

for (u in c(75, 150, 260)) {
  cat(u, "units : Rs", electricity_bill(u), "\n")
}
cat("Progressive: each slab charged at its own rate, then + Rs 50 service.\n")
cat("Working for 150: 100*2 + 50*3 + 50 = 200 + 150 + 50 = 400\n")

cat("\n===== 3. Monthly deposits with interest (for) =====\n")
balance <- 0
deposit <- 2000
for (month in 1:12) {
  balance <- balance * 1.005 + deposit
  cat("Month", month, ": balance =", round(balance, 2), "\n")
}
total_deposited <- deposit * 12
cat("Final balance     :", round(balance, 2), "\n")
cat("Total deposited   :", total_deposited, "\n")
cat("Interest earned   :", round(balance - total_deposited, 2), "\n")

cat("\n===== 4. Multiplication table of 7 =====\n")
n <- 7
product_sum <- 0
for (i in 1:12) {
  prod <- n * i
  product_sum <- product_sum + prod
  cat(n, "x", i, "=", prod, "\n")
}
cat("Sum of 12 products :", product_sum, "\n")

cat("\n===== 5. Savings target (while) =====\n")
savings <- 5000
months <- 0
cat("Start :", savings, "\n")
while (savings < 12000) {
  months <- months + 1
  savings <- savings + 750
  cat("Month", months, ": balance =", savings, "\n")
}
cat("Months required :", months, "\n")

cat("\n--- Modified start Rs 12500 ---\n")
savings2 <- 12500
months2 <- 0
cat("Start :", savings2, "\n")
while (savings2 < 12000) {
  months2 <- months2 + 1
  savings2 <- savings2 + 750
  cat("Month", months2, ": balance =", savings2, "\n")
}
cat("Months required :", months2, "\n")
cat("Already at/above target, so the while body never runs (0 months).\n")

cat("\n===== 6. Daily rainfall (repeat + sentinel) =====\n")
rainfall <- c(12, 0, 8, 25, 17, 999)
total_rain <- 0
valid_days <- 0
i <- 1
repeat {
  value <- rainfall[i]
  if (value == 999) {
    break
  }
  total_rain <- total_rain + value
  valid_days <- valid_days + 1
  i <- i + 1
}
mean_rain <- total_rain / valid_days
cat("Valid days :", valid_days, "\n")
cat("Mean rainfall (mm) :", mean_rain, "\n")

cat("\n===== 7. Temperatures (next / break) =====\n")
temps <- c(28, 31, -99, 34, 36, 42, 30, 29)

cat("With next (skip -99):\n")
for (t in temps) {
  if (t == -99) {
    next
  }
  cat(t, "\n")
}

cat("With break (stop above 40):\n")
processed <- numeric(0)
for (t in temps) {
  if (t > 40) {
    break
  }
  processed <- c(processed, t)
  cat(t, "\n")
}
cat("Processed before stop :")
print(processed)
cat("next skips one iteration; break exits the loop entirely.\n")

cat("\n===== 8. Pass / Fail with ifelse() =====\n")
marks <- c(42, 76, 89, 33, 60, 51, 95)

result50 <- ifelse(marks >= 50, "Pass", "Fail")
cat("Cutoff 50\n")
print(data.frame(marks, result50, stringsAsFactors = FALSE))

result60 <- ifelse(marks >= 60, "Pass", "Fail")
cat("\nCutoff 60\n")
print(data.frame(marks, result60, stringsAsFactors = FALSE))

cat("\n===== 9. Weekly sales =====\n")
sales <- c(4200, 5100, 0, 6300, 4800, 7200, 3900)
status <- ifelse(sales >= 5000, "Target met", "Below target")
cat("Day labels\n")
print(data.frame(day = 1:7, sales, status, stringsAsFactors = FALSE))

total_sales <- 0
for (s in sales) {
  total_sales <- total_sales + s
}
overall_avg <- total_sales / length(sales)
cat("\nTotal sales        :", total_sales, "\n")
cat("Overall average    :", round(overall_avg, 2), "\n")

sum_with_sales <- 0
days_with_sales <- 0
for (s in sales) {
  if (s == 0) {
    next
  }
  sum_with_sales <- sum_with_sales + s
  days_with_sales <- days_with_sales + 1
}
avg_with_sales <- sum_with_sales / days_with_sales
cat("Average (excl. 0)  :", round(avg_with_sales, 2), "\n")

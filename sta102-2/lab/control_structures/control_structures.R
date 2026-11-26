# STA102-2 Lab Assignment 4 — Arithmetic, Logical Ops & Control Structures
# Register No.: 2640227

cat("===== 1. Family budget =====\n")
income <- 25000
food <- 7500
education <- 4000
transport <- 2000
healthcare <- 1500
entertainment <- 2500

expenditure <- c(food, education, transport, healthcare, entertainment)
categories <- c("Food", "Education", "Transport", "Healthcare", "Entertainment")
names(expenditure) <- categories

total_expenditure <- sum(expenditure)
avg_expenditure <- mean(expenditure)
savings <- income - total_expenditure
pct_spent <- (expenditure / income) * 100

cat("Total expenditure :", total_expenditure, "\n")
cat("Average expenditure :", avg_expenditure, "\n")
cat("Savings :", savings, "\n")
cat("\nPercentage of income spent by category\n")
print(round(pct_spent, 2))

saves_20 <- savings >= 0.2 * income
cat("\nSaves at least 20% of income :", saves_20, "\n")

cat("\n===== 2. Student pass checks =====\n")
stats_marks <- 78
maths_marks <- 85
cs_marks <- 68
subject_marks <- c(Statistics = stats_marks, Mathematics = maths_marks,
                   Computer_Science = cs_marks)

passes_all <- all(subject_marks >= 40)
above_80_one <- any(subject_marks > 80)
avg_ok <- mean(subject_marks) >= 75

cat("Marks\n")
print(subject_marks)
cat("Passes all subjects (>= 40) :", passes_all, "\n")
cat("Above 80 in at least one     :", above_80_one, "\n")
cat("Average at least 75          :", avg_ok, "\n")
cat("All three conditions met     :", passes_all & above_80_one & avg_ok, "\n")

cat("\n===== 3. Bank customer category =====\n")
balance <- 62000
cat("Balance :", balance, "\n")
if (balance >= 50000) {
  cat("Category : Premium\n")
} else {
  cat("Category : Regular\n")
}

cat("\n===== 4. Crop productivity =====\n")
yield_tph <- 4.2
cat("Yield (tonnes/hectare) :", yield_tph, "\n")
if (yield_tph >= 5) {
  cat("Productivity : Excellent\n")
  cat("Recommendation : Maintain practices; share methods with nearby farms.\n")
} else if (yield_tph >= 3) {
  cat("Productivity : Good\n")
  cat("Recommendation : Fine-tune irrigation and nutrient timing to push toward Excellent.\n")
} else if (yield_tph >= 1.5) {
  cat("Productivity : Average\n")
  cat("Recommendation : Review soil health, seed variety, and pest control.\n")
} else {
  cat("Productivity : Poor\n")
  cat("Recommendation : Urgent soil test and agronomist visit; reconsider crop choice.\n")
}

cat("\n===== 5. Marks: Pass/Fail and grades =====\n")
marks <- c(85, 32, 67, 45, 28, 91, 56, 39, 72, 48)
result <- ifelse(marks >= 40, "Pass", "Fail")
grade <- ifelse(marks >= 80, "A",
         ifelse(marks >= 60, "B",
         ifelse(marks >= 40, "C", "F")))

report <- data.frame(marks, result, grade, stringsAsFactors = FALSE)
print(report)
cat("Passed :", sum(result == "Pass"), "\n")
cat("Failed :", sum(result == "Fail"), "\n")

cat("\n===== 6. Machine measurements (for / next / break) =====\n")
measurements <- c(12, 15, 18, 22, 14, 19, 25, 16, 13, 21)
inspected <- numeric(0)
skipped <- numeric(0)
terminating <- NA_real_

for (m in measurements) {
  if (m < 15) {
    skipped <- c(skipped, m)
    next
  }
  if (m > 20) {
    terminating <- m
    break
  }
  inspected <- c(inspected, m)
}

cat("Inspected :")
print(inspected)
cat("Skipped   :")
print(skipped)
cat("Terminating measurement :", terminating, "\n")

cat("\n===== 7. Laptop savings (while) =====\n")
savings_bal <- 10000
monthly_save <- 5000
laptop_cost <- 50000
months <- 0

cat("Month", months, ": accumulated =", savings_bal, "\n")
while (savings_bal < laptop_cost) {
  months <- months + 1
  savings_bal <- savings_bal + monthly_save
  cat("Month", months, ": accumulated =", savings_bal, "\n")
}
cat("Months required to reach", laptop_cost, ":", months, "\n")

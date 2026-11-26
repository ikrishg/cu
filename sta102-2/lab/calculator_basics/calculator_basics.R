# STA102-2 Lab Assignment 1 — R as a Calculator
# Register No.: 2640227

cat("===== 1. R as a calculator =====\n")
cat("1.1 :", sqrt((89 - 3)^4) + 12, "\n")
cat("1.2 :", 10^2 + (3 * 60) / 8 - 3, "\n")
cat("1.3 :", (5^3 * (6 - 2)) / (61 - 3 + 4), "\n")
cat("1.4 :", 22 + 1 - 4 + 64 - 22.25 * 14, "\n")
cat("1.5 :", ((0.44 * (1 - 0.44)) / 34)^(1 / 2), "\n")

cat("\n===== 2. m and n arithmetic =====\n")
m <- 5
n <- 7
cat("m =", m, ", n =", n, "\n")
cat("Sum        :", m + n, "\n")
cat("Difference :", m - n, "\n")
cat("Product    :", m * n, "\n")
cat("Quotient   :", m / n, "\n")

cat("\n===== 3. Square root of half the average =====\n")
vals <- c(25.2, 15, 16.44, 15.3, 18.6)
cat("Values :")
print(vals)
avg <- mean(vals)
cat("Step 1 — average           :", avg, "\n")
half_avg <- avg / 2
cat("Step 2 — half of average   :", half_avg, "\n")
root <- sqrt(half_avg)
cat("Step 3 — square root       :", root, "\n")

cat("\n===== 4. Object create and overwrite =====\n")
obj <- 3^2 * 4^(1 / 8)
cat("(a) 3^2 * 4^(1/8) :", obj, "\n")
obj <- obj / 2.33
cat("(b) overwritten / 2.33 :", obj, "\n")

cat("\n===== 5. Student survey variables =====\n")
age <- 19L
name <- "Ananya"
exam_marks <- c(78, 85, 72)
attendance <- TRUE
subjects <- c("Statistics", "Mathematics", "Computer Science")

vars <- list(
  age = age,
  name = name,
  exam_marks = exam_marks,
  attendance = attendance,
  subjects = subjects
)

for (label in names(vars)) {
  v <- vars[[label]]
  cat(label, ":\n")
  print(v)
  cat("  class  :", class(v), "\n")
  cat("  typeof :", typeof(v), "\n\n")
}

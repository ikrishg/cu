# STA102-2 Lab Assignment 2 — Vectors and Matrices
# Register No.: 2640227

cat("===== 1. Statistics marks vector =====\n")
marks <- c(78, 85, 92, 56, 67, 89, 45, 73)
cat("1) Marks vector\n")
print(marks)

cat("\n2) 2nd, 5th and 7th students\n")
print(marks[c(2, 5, 7)])

cat("\n3) Highest and lowest\n")
cat("Highest :", max(marks), "\n")
cat("Lowest  :", min(marks), "\n")

cat("\n4) Mean, median, variance, SD\n")
cat("Mean   :", mean(marks), "\n")
cat("Median :", median(marks), "\n")
cat("Var    :", var(marks), "\n")
cat("SD     :", sd(marks), "\n")

cat("\n5) Summary\n")
print(summary(marks))

cat("\n===== 2. Combine vectors A and B =====\n")
A <- c(12, 25, 18, 30, 45)
B <- c(15, 20, 35, 40)
combined <- c(A, B)
cat("1) Combined\n")
print(combined)

cat("\n2) Ascending and descending\n")
print(sort(combined))
print(sort(combined, decreasing = TRUE))

cat("\n3) Length :", length(combined), "\n")

cat("\n4) Elements > 20\n")
print(combined[combined > 20])

cat("\n5) Sum and product\n")
cat("Sum     :", sum(combined), "\n")
cat("Product :", prod(combined), "\n")

cat("\n===== 3. Sequences =====\n")
cat("1) Integers 1 to 50\n")
print(1:50)

cat("\n2) Odds 1 to 39\n")
print(seq(1, 39, by = 2))

cat("\n3) Multiples of 5 from 5 to 100\n")
print(seq(5, 100, by = 5))

cat("\n4) 20 down to 1\n")
print(20:1)

cat("\n===== 4. rep =====\n")
v <- c(2, 4, 6, 8, 10)
rep_times <- rep(v, times = 3)
rep_each <- rep(v, each = 3)
cat("1–3) Entire vector ×3 and each element ×3\n")
print(rep_times)
print(rep_each)

cat("\n4) Both descending\n")
print(sort(rep_times, decreasing = TRUE))
print(sort(rep_each, decreasing = TRUE))

cat("\n===== 5. Indian states =====\n")
states <- c("Karnataka", "Kerala", "Tamil Nadu", "Maharashtra", "Gujarat")
cat("States\n")
print(states)

cat("\n1) Third element :", states[3], "\n")

states <- c(states, "Rajasthan")
cat("\n2) After adding Rajasthan\n")
print(states)

states[2] <- "Goa"
cat("\n3) Second replaced with Goa\n")
print(states)

cat("\n4) Length :", length(states), "\n")

cat("\n5) Alphabetical\n")
print(sort(states))

cat("\n===== 6. Matrix 3×4 =====\n")
mat <- matrix(1:12, nrow = 3, ncol = 4)
cat("1–2) Matrix\n")
print(mat)

cat("\n3) Element [2, 3] :", mat[2, 3], "\n")

cat("\n4) First row and last column\n")
print(mat[1, ])
print(mat[, 4])

cat("\n5) Row sums and column sums\n")
print(rowSums(mat))
print(colSums(mat))

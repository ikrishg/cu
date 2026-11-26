# STA102-2 Lab Assignment 3 — Data Structures in R
# Register No.: 2640227

cat("===== 1. Student scalars and types =====\n")
name <- "Priya"
age <- 19L
semester_fee <- 24500.50
attendance <- TRUE
observation <- 3 + 4i

cat("a) Variables\n")
print(list(name = name, age = age, semester_fee = semester_fee,
           attendance = attendance, observation = observation))

cat("\nb) typeof / class\n")
vars <- list(name, age, semester_fee, attendance, observation)
labels <- c("name", "age", "semester_fee", "attendance", "observation")
for (i in seq_along(vars)) {
  cat(labels[i], ": typeof =", typeof(vars[[i]]),
      ", class =", class(vars[[i]]), "\n")
}

cat("\nc) Conversions\n")
age_numeric <- as.numeric(age)
name_character <- as.character(name)
cat("age as numeric :", age_numeric, "(", class(age_numeric), ")\n")
cat("name as character :", name_character, "(", class(name_character), ")\n")

cat("\n===== 2. Statistics marks vector =====\n")
marks <- c(65, 78, 92, 56, 84, 73, 89, 95)
cat("a) Marks vector\n")
print(marks)

cat("\nb) Third and sixth students\n")
print(marks[c(3, 6)])

cat("\nc) Replace second student with 82\n")
marks[2] <- 82
print(marks)

cat("\nd) Highest and lowest\n")
cat("Highest :", max(marks), "\n")
cat("Lowest  :", min(marks), "\n")

cat("\ne) Mean and standard deviation\n")
cat("Mean :", mean(marks), "\n")
cat("SD   :", sd(marks), "\n")

cat("\nf) Ascending order\n")
print(sort(marks))

cat("\n===== 3. Student list =====\n")
student <- list(
  Name = "Rahul",
  Register_Number = 1025,
  Age = 20,
  Subject_Marks = c(78, 85, 92),
  Scholarship = TRUE
)

cat("b) Student list\n")
print(student)

cat("\nc) Structure\n")
str(student)

cat("\nd) Register number and subject marks\n")
print(student$Register_Number)
print(student$Subject_Marks)

cat("\ne) Average of subject marks\n")
cat("Average :", mean(student$Subject_Marks), "\n")

cat("\nf) Add Department\n")
student$Department <- "Data Science"
print(student)

cat("\ng) Age set to 21\n")
student$Age <- 21
print(student$Age)

cat("\n===== 4. Subject marks matrix =====\n")
subject_marks <- matrix(
  c(78, 85, 90,
    88, 72, 81,
    92, 95, 89,
    65, 78, 74),
  nrow = 4, ncol = 3, byrow = TRUE
)
rownames(subject_marks) <- c("S1", "S2", "S3", "S4")
colnames(subject_marks) <- c("Statistics", "Mathematics", "Computer Science")

cat("a-b) Matrix with names\n")
print(subject_marks)

cat("\nc) Third student\n")
print(subject_marks[3, ])

cat("\nd) Total marks per subject\n")
print(colSums(subject_marks))

cat("\ne) Average marks per student\n")
print(rowMeans(subject_marks))

cat("\nf) Highest mark in the matrix\n")
cat("Highest :", max(subject_marks), "\n")

cat("\n===== 5. Branch sales array =====\n")
sales <- array(
  c(120, 100, 140,
    150, 130, 160,
    140, 125, 155,
    160, 145, 175),
  dim = c(3, 2, 2),
  dimnames = list(
    Branch = c("Branch 1", "Branch 2", "Branch 3"),
    Quarter = c("Q1", "Q2"),
    Year = c("Year 1", "Year 2")
  )
)

cat("a-b) Sales array\n")
print(sales)

cat("\nc) Branch 2, Q2, Year 2\n")
print(sales["Branch 2", "Q2", "Year 2"])

cat("\nd) Total sales per branch (both years)\n")
print(apply(sales, 1, sum))

cat("\ne) Total sales per year\n")
print(apply(sales, 3, sum))

cat("\n===== 6. Satisfaction factor =====\n")
responses <- c("High", "Medium", "Low", "High", "Medium",
               "High", "Low", "Medium", "High", "Low")
cat("a) Character vector\n")
print(responses)

satisfaction <- factor(responses)
cat("\nb) Factor\n")
print(satisfaction)

cat("\nc) Levels\n")
print(levels(satisfaction))

cat("\nd) Frequency\n")
print(table(satisfaction))

satisfaction_ord <- factor(
  responses,
  levels = c("Low", "Medium", "High"),
  ordered = TRUE
)
cat("\ne) Ordered factor\n")
print(satisfaction_ord)
print(levels(satisfaction_ord))

cat("\n===== 7. Academic records data frame =====\n")
Name <- c("Anu", "Balu", "Chitra", "Deepak", "Esha")
Age <- c(19, 20, 19, 21, 20)
Marks <- c(85, 72, 91, 65, 78)
Attendance <- c(92, 85, 96, 78, 88)

records <- data.frame(Name, Age, Marks, Attendance, stringsAsFactors = FALSE)

cat("a-b) Data frame\n")
print(records)

cat("\nc) Structure and summary\n")
str(records)
print(summary(records))

cat("\nd) Names with marks above 80\n")
print(records$Name[records$Marks > 80])

cat("\ne) Average marks and attendance\n")
cat("Average marks      :", mean(records$Marks), "\n")
cat("Average attendance :", mean(records$Attendance), "\n")

records$Result <- ifelse(records$Marks >= 40, "Pass", "Fail")
cat("\nf) Result column\n")
print(records)

cat("\ng) Marks > 80 and attendance > 85\n")
print(subset(records, Marks > 80 & Attendance > 85))

cat("\n===== 8. Household expenditure data frame =====\n")
Household_ID <- c("H1", "H2", "H3", "H4", "H5", "H6", "H7", "H8")
Family_Size <- c(4, 5, 3, 6, 4, 2, 5, 3)
Monthly_Income <- c(45000, 52000, 38000, 60000, 48000, 30000, 55000, 42000)
Monthly_Expenditure <- c(32000, 38000, 27000, 45000, 35000, 22000, 40000, 29000)
Residence <- c("Urban", "Rural", "Urban", "Rural", "Urban", "Rural", "Urban", "Rural")

households <- data.frame(
  Household_ID, Family_Size, Monthly_Income, Monthly_Expenditure, Residence,
  stringsAsFactors = FALSE
)

cat("a-b) Household data frame\n")
print(households)

households$Residence <- factor(households$Residence)
cat("\nc) Residence as factor\n")
print(households$Residence)

cat("\nd) Structure and summary\n")
str(households)
print(summary(households))

cat("\ne) Average income and expenditure\n")
cat("Average income      :", mean(households$Monthly_Income), "\n")
cat("Average expenditure :", mean(households$Monthly_Expenditure), "\n")

cat("\nf) Expenditure exceeds 35000\n")
print(subset(households, Monthly_Expenditure > 35000))

cat("\ng) Average income by residence\n")
print(tapply(households$Monthly_Income, households$Residence, mean))

households$Savings <- households$Monthly_Income - households$Monthly_Expenditure
cat("\nh) Savings column\n")
print(households)

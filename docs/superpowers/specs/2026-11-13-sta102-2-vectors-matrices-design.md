# STA102-2 Assignment 2 — Vectors & Matrices

**Date:** 2026-11-13  
**Course:** STA102-2 R Programming  
**Register No.:** 2640227  
**Status:** Approved design (awaiting spec review before implementation)

## Goal

Ship Assignment 2 as a single R script plus markdown report, matching Assignment 1’s lab workflow, covering vectors, sequences, repetition, character vectors, and matrices from the CHRIST brief dated 12/11/2026.

## Layout

| Path | Role |
|------|------|
| `sta102-2/lab/vectors_matrices/vectors_matrices.R` | One script; six numbered exercises |
| `sta102-2/lab/vectors_matrices/README.md` | Report: intro → objectives → results → conclusion → back-link |
| `sta102-2/lab/README.md` | Add index row for topic 2 |
| `sta102-2/temp/2640227_Lab2.R` | Classroom copy (gitignored `temp/`) |
| `sta102-2/temp/2640227_Lab2.docx` | Pandoc from README (gitignored `temp/`) |

No console screenshots in this pass; add WebP/PNG embeds later if needed.

## Script design

Mirror `calculator_basics.R`: section banners via `cat`, labelled output lines, no packages beyond base R.

1. **Marks vector** — `c(78, 85, 92, 56, 67, 89, 45, 73)`; extract indices 2, 5, 7; `max`/`min`; `mean`/`median`/`var`/`sd`; `summary`.
2. **Combine A & B** — A = `(12, 25, 18, 30, 45)`, B = `(15, 20, 35, 40)`; `c(A, B)`; `sort` ascending and `sort(..., decreasing = TRUE)`; `length`; subset `> 20`; `sum`/`prod`.
3. **Sequences** — `1:50` or `seq(1, 50)`; odds `seq(1, 39, by = 2)`; multiples of 5 `seq(5, 100, by = 5)`; `20:1`.
4. **`rep`** — vector `(2, 4, 6, 8, 10)`; `rep(v, times = 3)` and `rep(v, each = 3)` in separate variables; both displayed descending via `sort(..., decreasing = TRUE)`.
5. **Character states** — five Indian states (Karnataka, Kerala, Tamil Nadu, Maharashtra, Gujarat); show 3rd (Tamil Nadu); append Rajasthan; replace 2nd (Kerala → Goa); `length`; `sort` alphabetical.
6. **Matrix** — `matrix(1:12, nrow = 3, ncol = 4)` (default column-major); print; `[2, 3]`; first row and last column; `rowSums`/`colSums`.

## Report design

Match Assignment 1 voice and structure:

- Header: course, Assignment 2, register no., date **12-Nov-2026** (brief date).
- Short intro on using R vectors/matrices for marks and state lists.
- Numbered objectives mirroring the six exercises.
- Results tables / code-style values from a real `Rscript` run.
- Brief conclusion on vector ops, sequences, `rep`, and matrix indexing/sums.
- `[← Back to Lab](../README.md)`.

## Out of scope

- Console screenshot assets
- R Markdown / knitr workflow
- Split multi-file R scripts
- Committing unless explicitly requested

## Success criteria

- Script runs cleanly under `Rscript`.
- README numbers match script output.
- Lab index lists the new folder.
- `temp/2640227_Lab2.R` and `.docx` exist for Classroom upload.

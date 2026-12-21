## Learned User Preferences

- Prefer READMEs that lead with project or domain narrative, not module lists, file inventories, or build/run instructions
- Still include numbered indexes (question/topic tables) in folder READMEs for programs and flowcharts
- Subdirectory READMEs should end with a parent back-link in the style `← Back to CSC101-1`
- Prefer flat descriptive `.c` / `.py` filenames for lab and assignment programs rather than numbered `N/main.c` subfolders
- Flowchart exports should be compressed WebP with name and register number removed
- Course C stays single `.c` files (no custom headers unless the brief requires them)
- Full voice and craft guides live in [docs/](docs/) (`coding.md`, `writing.md`); follow those when matching his style
- Strip useless comments and keep coursework code unslopped so it reads like his own submission
- Prefer clang over gcc when compiling C; render submission screenshots as programmatic Ghostty-style terminals
- Lab programs should feel like usable apps, not labeled task dumps (`=== TASK N ===`)
- CSC201-2 labs use the Nexus blockchain-exchange domain, with each lab merged into one menu program
- Lab manuals should use very detailed algorithms rather than diagrams

## Learned Workspace Facts

- Repo `cu` holds CHRIST University coursework across Semester I (`csc101-1`, `csc161-1`, `sta101-1`, `sta161-1`) and Semester II (`csc201-2`, `csc202-2`, `csc261-2`, `sta102-2`)
- STA102-2 is R Programming with `lab/<topic>/` folders (tracked `.R`, report `README.md`, and `.Rmd` when Classroom wants Word); reg-number copies and `.docx` via `rmarkdown::render` into gitignored `temp/`; console screenshots live in the lab folder so GitHub Pages can render them
- CSC101-1 is organized as `assignments/`, `lab/`, `flowcharts/`, and `project/`
- CSC101-1 `lab/` programs share a wildlife census and conservation domain
- CSC101-1 `project/` is the Kwish Swiss Bank group project
- CSC101-1 `flowcharts/` stores algorithm flowchart WebPs
- CSC201-2 is Data Structures (structures, arrays, strings with functions and pointers); `assignments/` keep the wildlife census theme; `lab/` holds one Nexus exchange menu program per lab (trade tape, token prices, blockchain, chain rollback, balance stack, mempool)
- CSC261-2 is Python Programming with `lab/` (library fines domain) and `practice/`
- `docs/` captures coding and writing style from `cu`, GitHub `ikrishg`, and his blog/site; `docs/render_ghostty_terminal.py` renders Ghostty-style console screenshots
- Repo publishes as a Jekyll GitHub Pages site (`jekyll-theme-primer`, `ikrishg.github.io/cu`); keep coursework PDFs/docx/xlsx viewable
- License is Creative Commons Attribution 4.0 (CC BY 4.0)
- CSC161-1 compressed WebP assets live under `csc161-1/assets/`

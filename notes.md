# Wordle Clone — Learning Notes

A C++ learning project. The goal is two-fold:
1. Build a working Wordle clone in the terminal.
2. Learn modern C++ idioms along the way.

## Decisions
- **Language:** C++17 (using `g++ -std=c++17 -Wall -Wextra -Wpedantic`)
- **UI:** Plain terminal (`std::cin` / `std::cout`)
- **Build:** Plain Makefile
- **Dependencies:** Standard library only

## Roadmap / Milestones

### Stage 1 — Project skeleton & build
- Directory layout: `src/`, `include/`, `Makefile`, a word-list file later
- Minimal `main.cpp` that compiles and runs
- Makefile builds with `-std=c++17 -Wall -Wextra -Wpedantic`
- **C++ concepts:** translation units, header vs source split, compiler warnings

### Stage 2 — Game core (logic only, no I/O)
- A `Game` class holding the secret word and the guess history
- A `judge(guess)` function returning per-letter feedback (Green / Yellow / Gray)
- Handle duplicate-letter rule correctly (e.g. secret `ALLOY`, guess `LLAMA`)
- **C++ concepts:** `enum class`, `std::array<Feedback, 5>`, `const`-correctness, separating logic from I/O for testability

### Stage 3 — I/O loop
- Read guesses with `std::getline`, validate length, lowercase normalization
- Print the board after each guess
- Handle win / lose
- **C++ concepts:** input validation, `std::string_view`, why `std::cin >> s` is fragile

### Stage 4 — Word list
- Load valid guesses + answers from a file
- Validate that the guess is a real word
- Pick a random secret with `<random>` (not `rand()`)
- **C++ concepts:** file I/O, `std::unordered_set`, the modern `<random>` library

### Stage 5 — Polish (optional)
- ANSI color output for green/yellow tiles
- Hard mode
- Stats / streaks
- Simple unit tests for the judge function

## C++ idioms log
(We'll add notes here as we go — short reminders of "why this way and not that way".)

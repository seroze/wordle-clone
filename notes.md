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

  Try this

  make           # build
  make run       # build + run
  make clean     # nuke build artifacts
  touch src/main.cpp && make    # only rebuilds the file that changed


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

### Stages 4 & 5 — quick recap
- **File I/O with RAII**: `std::ifstream` opens in the ctor, closes in the dtor. No `close()` call needed; no leak on exceptions.
- **`std::unordered_set` for O(1) lookup**, `std::vector` for O(1) indexed access. Two containers, same data — costs ~10 KB, worth it.
- **Modern `<random>`**: `std::mt19937` engine + `std::uniform_int_distribution`. `std::random_device` seeds it. Avoid `rand()`/`srand()` — low quality and modulo-bias.
- **Exceptions for "constructor failed"**: throw from `WordList` ctor on bad file; wrap the whole `main` body in one try/catch.
- **ANSI escape codes**: `\x1b[30;42m … \x1b[0m` for "black text on green background, then reset." `isatty(STDOUT_FILENO)` lets us skip colors when piped.
- **Separate test binary**: `tests/test_judge.cpp` links against `Game.o` only (no `main.o`, no `WordList.o`). Two pattern rules in the Makefile (`src/%.cpp` and `tests/%.cpp`) keep this clean.

### Running
```
make           # build wordle
make run       # play
make test      # run the judge tests
./wordle data/words.txt 42   # deterministic — same word every run
```

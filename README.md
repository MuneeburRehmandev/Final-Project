# Wordle (C++ Console Edition)

Programming Fundamentals Final Project by **Muneeb** and **BSAI26010**.

## Game Rules

Wordle is a 5-letter word guessing game played in the terminal. You have **6 attempts** to guess the secret word. Each guess must be a valid 5-letter alphabetic word in the dictionary.

* **Green:** Letter is in the word and in the correct position.
* **Yellow:** Letter is in the word, but in the wrong position.
* **Red:** Letter is not in the word.

## Technical Overview

* **Modular Architecture:** Separated into `.h` and `.cpp` modules with `#pragma once` include guards and built using CMake (C++20).
* **Binary Search Lookup:** Dictionary validation runs in `O(log N)` time against a sorted word list.
* **Two-Pass Feedback Algorithm:** Checks exact matches (Green) before misplaced letters (Yellow) using a `used[5]` tracker so duplicate letters do not produce false yellow hints.
* **Struct-Based Board:** Stores the 6×5 game grid using nested structs (`characterinfo` inside `box`) for each tile's letter and color status.
* **Cross-Platform ANSI Colors:** Works natively on Linux terminals and enables `ENABLE_VIRTUAL_TERMINAL_PROCESSING` via `<windows.h>` (`#ifdef _WIN32`) on Windows.

## Project Structure

| File | Responsibility |
| :--- | :--- |
| `main.cpp` | Entry point, Windows ANSI setup, menu loop, and core game loop |
| `Module1.h` / `Module1.cpp` | Guess validation (5 letters, alphabetic, uppercase conversion), rules, and menu display |
| `Module2.h` / `Module2.cpp` | Reading `words.txt` into memory and picking a random target word |
| `Module3.h` / `Module3.cpp` | Binary search dictionary check (`doeswordexistindic`) |
| `Module4.h` / `Module4.cpp` | Two-pass letter matching and status assignment (`colour`) |
| `Module5.h` / `Module5.cpp` | 6×5 grid structs, board reset, row updates, and colored terminal rendering |
| `Module6.h` / `Module6.cpp` | Streak and statistics tracking |
| `words.txt` | Dictionary file (up to 1,000 uppercase 5-letter words, sorted alphabetically) |
| `CMakeLists.txt` | CMake build configuration (C++20) |

## Build & Run

### Requirements
* CMake 3.20+
* A C++20-compatible compiler (GCC, MinGW, or Clang)

### Command Line
```bash
git clone https://github.com/MuneeburRehmandev/Final-Project/
cd Final_Project
cmake -B build
cmake --build build
```

Place `words.txt` in the same directory as the `Final_Project` executable (unless copied automatically by CMake), then run:

```bash
# Linux / macOS
./build/Final_Project

# Windows
.\build\Final_Project.exe
```

### CLion (Windows)
1. Open the repository folder in CLion and reload `CMakeLists.txt`.
2. Ensure `words.txt` is inside `cmake-build-debug/` (or set the Run Configuration working directory to `$ProjectFileDir$`).
3. Open **Run → Edit Configurations** and check **Emulate terminal in the output console** so ANSI colors render properly.

## Dictionary Format

Because `Module3` uses binary search, any edits to `words.txt` must remain:
* **All uppercase** (`A`–`Z`)
* **Exactly 5 letters per word**
* **Sorted in strict alphabetical order**

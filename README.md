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
* **Binary Stats Persistence:** Saves and loads player statistics (games played, wins, streaks) in binary format along with game history.
* **Cross-Platform Terminal Clearing:** Uses `#ifdef _WIN32` to call `system("cls")` on Windows and `system("clear")` on Linux/macOS, with ANSI color codes for tile feedback.

## Project Structure

| File | Responsibility |
| :--- | :--- |
| `main.cpp` | Entry point, cross-platform screen clearing, menu loop with input validation, and core game loop |
| `Module1.h` / `Module1.cpp` | Guess validation (5 letters, alphabetic, uppercase conversion), rules, and menu display |
| `Module2.h` / `Module2.cpp` | Reading `words.txt` into memory and picking a random target word |
| `Module3.h` / `Module3.cpp` | Binary search dictionary check (`doeswordexistindic`) |
| `Module4.h` / `Module4.cpp` | Two-pass letter matching and status assignment (`colour`) |
| `Module5.h` / `Module5.cpp` | 6×5 grid structs, board reset, row updates, and colored terminal rendering |
| `Module6.h` / `Module6.cpp` | Binary statistics persistence, game history logging, and streak tracking |
| `words.txt` | Dictionary file (up to 2,500 uppercase 5-letter words, sorted alphabetically) |
| `CMakeLists.txt` | CMake build configuration (C++20) |

## Build & Run

### Requirements
* CMake 3.20+
* A C++20-compatible compiler (GCC, MinGW, or Clang)

### Command Line
```bash
git clone https://github.com/MuneeburRehmandev/Final-Project/
cd Final-Project
cmake -B build
cmake --build build

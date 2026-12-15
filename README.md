# Wordle (C++ / SFML GUI)

Programming Fundamentals Final Project by **Muneeb** and **BSAI26010**.

## Game Rules

Wordle is a 5-letter word guessing game. You have **6 attempts** to guess the secret word. Every guess must be a valid 5-letter word from the dictionary.

* **Green:** Letter is in the word and in the correct position.
* **Yellow:** Letter is in the word, but in the wrong position.
* **Red:** Letter is not in the word.

## Features & Controls

* **Desktop GUI (SFML 3.1.0):** `500×680` dark-themed window with 8x anti-aliasing, pixel-snapped text, rounded tiles, and DPI awareness on Windows.
* **Dual Input:** Play using your physical keyboard or by clicking the live color-coded on-screen QWERTY keyboard.
* **Built-in Screens:** Switch between the Game board, **Stats** (games played, win rate, current/best streak, and guess distribution chart), and **Rules** without leaving the window.
* **Persistent Stats:** Automatically saves statistics in binary format (`stats.dat`) and appends round results to `game_history.txt`.

| Input | Action |
| :--- | :--- |
| `A`–`Z` / On-screen keys | Type letters |
| `Enter` / `ENT` | Submit guess (or start a new round after game over) |
| `Backspace` / `DEL` | Delete last letter |
| `Tab` / **STATS** button | Toggle Statistics screen |
| `F1` / **RULES** button | Toggle Rules screen |
| `Esc` | Return to game (or quit from main board) |

## Technical Overview

* **Modular Architecture:** Separated into `.h` and `.cpp` modules with `#pragma once` include guards and built with CMake (C++20).
* **Binary Search Lookup:** Dictionary validation runs in `O(log N)` time against a sorted word list.
* **Two-Pass Feedback Algorithm:** Evaluates exact matches (Green) before misplaced letters (Yellow) using a `used[5]` tracker so duplicate letters never trigger false yellow hints.
* **Struct-Based Board:** Stores the 6×5 game board using nested structs (`characterinfo` inside `box`) for each tile's letter and match status.
* **Automated Dependency Management:** CMake `FetchContent` pulls and statically links SFML 3.1.0 automatically (`BUILD_SHARED_LIBS OFF`).

## Project Structure

| File | Responsibility |
| :--- | :--- |
| `main.cpp` | SFML window setup, event handling (keyboard & mouse), rendering, on-screen keyboard, Stats/Rules screens |
| `Module1.h` / `Module1.cpp` | Guess validation (5 alphabetic letters, uppercase conversion) |
| `Module2.h` / `Module2.cpp` | Loading `words.txt` (with UTF-8 BOM handling) and selecting a random target word |
| `Module3.h` / `Module3.cpp` | Binary search dictionary lookup (`doeswordexistindic`) |
| `Module4.h` / `Module4.cpp` | Two-pass letter matching and status assignment (`colour`) |
| `Module5.h` / `Module5.cpp` | 6×5 grid structs (`characterinfo`, `box`), board reset, and row updates |
| `Module6.h` / `Module6.cpp` | Binary stats persistence (`stats.dat`), history logging (`game_history.txt`), and streak tracking |
| `words.txt` | Dictionary file (up to 2,500 uppercase 5-letter words, sorted alphabetically) |
| `font.ttf` | TrueType font bundled for SFML text rendering |
| `Wordle.exe` | Pre-built standalone 64-bit Windows executable (statically linked, no external DLLs required) |
| `CMakeLists.txt` | CMake 3.28+ configuration with SFML 3.1.0 `FetchContent` and static linking |

## Quick Play on Windows (No IDE Required)

1. Download or clone this repository. If downloaded as a `.zip`, right-click it and choose **Extract All** first.
2. Keep **`Wordle.exe`**, **`words.txt`**, and **`font.ttf`** in the same folder.
3. Double-click **`Wordle.exe`** (if Windows SmartScreen appears, click **More info → Run anyway**).

## Build from Source

### Requirements
* CMake 3.28+
* Git (required by CMake `FetchContent` on the first build to fetch SFML 3.1.0)
* A C++20-compatible compiler (GCC, MinGW-w64, Clang, or MSVC)

### Linux (Ubuntu / Debian)
Install SFML's graphics/windowing development libraries once:
```bash
sudo apt update
sudo apt install cmake make libxrandr-dev libxcursor-dev libxi-dev libudev-dev libfreetype-dev libgl1-mesa-dev libegl1-mesa-dev libharfbuzz-dev
```

Clone, build, and run:
```bash
git clone [https://github.com/MuneeburRehmandev/Final-Project.git](https://github.com/MuneeburRehmandev/Final-Project.git)
cd Final-Project
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
./build/Wordle
```

### Windows (CLion)
1. Ensure **Git for Windows** is installed and available in `PATH`.
2. Clone or pull the repository and open the folder in CLion (using the bundled MinGW toolchain and CMake 3.28+).
3. Wait 1–2 minutes for the first CMake reload to fetch SFML 3.1.0 (cached locally for future builds).
4. Select the **`Wordle`** target and click **Run** (add a **Release** CMake profile in Settings to build a standalone `Wordle.exe`).

### Cross-Compiling `Wordle.exe` from Linux
With `g++-mingw-w64-x86-64-posix` installed:
```bash
cmake -B cmake-build-win \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_SYSTEM_NAME=Windows \
  -DCMAKE_C_COMPILER=x86_64-w64-mingw32-gcc-posix \
  -DCMAKE_CXX_COMPILER=x86_64-w64-mingw32-g++-posix \
  -DCMAKE_RC_COMPILER=x86_64-w64-mingw32-windres \
  -DCMAKE_FIND_ROOT_PATH=/usr/x86_64-w64-mingw32 \
  -DCMAKE_FIND_ROOT_PATH_MODE_PROGRAM=NEVER \
  -DCMAKE_FIND_ROOT_PATH_MODE_LIBRARY=ONLY \
  -DCMAKE_FIND_ROOT_PATH_MODE_INCLUDE=ONLY \
  -DSFML_USE_SYSTEM_DEPS=OFF
cmake --build cmake-build-win -j$(nproc)
```

## Dictionary Format

Because `Module3` uses binary search, any edits to `words.txt` must remain:
* **All uppercase** (`A`–`Z`)
* **Exactly 5 letters per word**
* **Sorted in strict alphabetical order**

## Console Version

The original terminal-only build is preserved under the `v1-console` Git tag:
```bash
git checkout v1-console
```

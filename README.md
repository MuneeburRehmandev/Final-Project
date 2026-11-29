Wordle (C++ Console Edition)

Programming Fundamentals Final Project by **Muneeb** and **Anam**.

## Game Rules
Wordle is a 5 letter word guessing game played in the terminal. Each guess must be a valid 5-letter alphabetic word.
- **Green:** Letter is in the word and in the correct position.
- **Yellow:** Letter is in the word, but in the wrong position.
- **Red:** Letter is not in the word.

## Project Structure
- `main.cpp` — Entry point and main menu loop.
- `Module1.h` / `Module1.cpp` — Game instructions (`Readme`), main menu display, and 5-letter input validation.
- `Module2.h` / `Module2.cpp` — Dictionary loading, random word selection, Wordle matching algorithm, and streak/stats persistence.
- `CMakeLists.txt` — CMake build configuration (C++20).

## How to Build & Run

### Using CLion / CMake
1. Open the project folder in CLion.
2. Reload `CMakeLists.txt` if prompted.
3. Select the `Final_Project` target and click **Run**.

### Using Terminal (`g++`)
```bash
g++ -std=c++20 main.cpp Module1.cpp Module2.cpp -o wordle
./wordle

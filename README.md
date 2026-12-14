# Question Management & Automated Grading Subsystem (C++)

## Technologies
- C++17
- Object-Oriented Programming (Polymorphism, Composition, Aggregation)
- STL (`std::shared_ptr`, `std::vector`, `std::string`)
- Levenshtein Distance Algorithm (fuzzy string matching)
- Custom Unit Testing Framework (`minitest.h`)
- GNU Make (`mingw32-make`) & `g++`

This project demonstrates a modular C++ subsystem for managing test questions, editing question banks via CLI, and automatically evaluating answers (including partial credit and typo tolerance), built with OOP principles and covered by unit tests.

## Project Structure
- `Pitannya.h` / `Pitannya.cpp` — Question class hierarchy (`Pytannya`, `TekstovePytannya`, `PytannyaIzVyborom`, `ChastkovePytannya`), option composition (`Variant`), and answer grading logic.
- `NaborPytan.h` / `NaborPytan.cpp` — Question set manager using `std::shared_ptr` aggregation and test result calculation (`Rezultat`).
- `TekstUtils.h` / `TekstUtils.cpp` — String normalization and Levenshtein distance calculation for partial text matching.
- `Editor.h` / `Editor.cpp` — Console-based interactive editor for creating and modifying questions.
- `main.cpp` — Entry point and interactive demo workflow.
- `tests/` — Unit test suite (`minitest.h`) covering grading rules, text utilities, and edge cases.
- `docs/` — Architecture diagrams and supplementary documentation.
- `Makefile` — Automated build configuration.

## Getting Started

1) Prerequisites
- `g++` compiler (with C++17 support) installed
- `mingw32-make` (or `make`) installed

2) Build the project
- Option A (Using Makefile):
  `mingw32-make`
- Option B (Manual compilation via g++):
  `g++ -std=c++17 -Wall -Wextra main.cpp Pitannya.cpp NaborPytan.cpp TekstUtils.cpp Editor.cpp -o demo.exe`
  `g++ -std=c++17 -Wall -Wextra tests/*.cpp Pitannya.cpp NaborPytan.cpp TekstUtils.cpp -o tests_bin.exe`

3) Usage & Testing
- Run the main interactive application:
  `./demo.exe`
  Follow the console menu to create, view, or edit questions and run a sample knowledge test. Text answers are automatically evaluated with typo tolerance based on Levenshtein distance.
- Run the unit test suite:
  `./tests_bin.exe`
  Executes automated test cases (`TEST`, `CHECK_EQ`, `CHECK_NEAR`, `CHECK_THROWS`) and prints pass/fail summary to the console.

## Notes
- Memory management relies on RAII and smart pointers (`std::shared_ptr`) to prevent leaks across question sets.
- Question types are decoupled via polymorphism, making it straightforward to add new grading strategies.
- Compiled binaries (`*.exe`, `*.o`, `obj/`) are excluded from version control via `.gitignore`.
- Developed as a multi-lab OOP project at IPSA, Igor Sikorsky Kyiv Polytechnic Institute (KPI).
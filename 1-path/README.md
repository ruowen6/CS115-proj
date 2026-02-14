# 1-path

A small C++ project for **COMP.CS.115: Programming 3: Interfaces** (Tampere University).  
The project models a rectangular tile/grid gameboard (Path-style puzzle) and provides basic operations to query and manipulate tiles, with a small Qt Test unit test suite.

## 1) Background / Purpose

This project is an educational exercise for practicing core C++ topics used in COMP.CS.115, including class design, header/source separation, and simple unit testing. The implementation focuses on separating game/board logic from any UI-specific code, so the core logic remains clean and testable.

## 2) How to Use

**Prerequisites**
- A C++ compiler with C++17 support (e.g., `g++`, `clang++`).
- Optional: Qt 5/6 and `qmake` / Qt Creator if you want to build using the `.pro` files and run Qt Test.

### Build (quick, without Qt)
If the code does not depend on Qt libraries, you can compile with:

```bash
cd 1-path
g++ -std=c++17 -O2 -Wall -Wextra main.cpp gameboard.cpp button.cpp -I. -o path
```

### Run
After building, run the produced executable from this folder:

```bash
./path
```

Behavior depends on the provided implementation: the program typically demonstrates a simple board creation and may print or open a window showing the board. See `main.cpp` for example usage and runtime behaviour.

### Running the tests
The repository contains a small test project in `gameboard_test/`. To build and run the tests with Qt's test framework, do:

```bash
cd 1-path/gameboard_test
qmake gameboard_test.pro
make
./gameboard_test
```

If you prefer to port tests to another framework or run them as simple programs, inspect `tst_gbtest.cpp` for the test cases and expected assertions.

## 3) Related / Supplementary Notes

- The code is organized with `.hh` headers for declarations and `.cpp` files for definitions.
- The design aims to keep public interfaces small and keep implementation details inside source files.
- `path.pro` contains the Qt project configuration, and `gameboard_test/` contains the unit test entry point.

## References & Credits

- Course exercise for COMP.CS.115 — adapted as a compact example project structure.
- Qt documentation (if using Qt) for building and testing with `qmake` / Qt Test.
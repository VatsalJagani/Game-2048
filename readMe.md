# 2048 Game

Developer - VATSAL JAGANI
Contact - vatsaljagani85@gmail.com

The 2048 puzzle in plain C, in the terminal, with no graphics library. Runs on Windows, Linux and macOS.

![2048 in the terminal](2048.jpg)

## Play

- **Move:** arrow keys or W A S D.
- **Win:** make a box with 2048.
- **Moves:** you have 2048 moves. The score shows how many are left.
- **Quit:** Esc or Q.

## Build

**Linux and macOS**

```bash
make
./2048                 # add --skip-intro to go straight to the game
```

**Windows**

- Download `2048.exe` from the latest successful [Build and test](../../actions/workflows/build.yml) run (under Artifacts), or
- build it with [MinGW-w64](https://www.mingw-w64.org/): `gcc -std=c99 -O2 -o 2048.exe 2048.c`

## Test

```bash
make test
```

This runs the game-logic tests in `tests/test_2048.c` and plays the built game with scripted keys. GitHub Actions runs them on Linux (gcc and clang, with sanitizers) and macOS, and builds the Windows exe.

## Programmer Perspective
Java code and Android code is already available on internet for the same game.
This program is created in C, Graphics is not used, Still it is Well formed.
Windows uses `conio.h` for the keyboard; Linux and macOS use the terminal's raw mode, so the same file builds everywhere.

## Direct from Developer
This is my first special coding project.
Special thanks to Haresh Karena for their valuable inspiration.
Idea is already avaible I try to just apply different language.

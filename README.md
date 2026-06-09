# Taytris

A classic Tetris clone written in C++23 and [raylib](https://www.raylib.com/).

## Features

- Standard 10×20 playfield with classic-style beveled blocks
- 7-bag randomizer (one of each tetromino per bag)
- Ghost piece preview
- Next-piece panel
- Score, lines, and level tracking
- Speed increases as you clear lines
- Game over screen with restart

## Controls

| Key | Action |
|-----|--------|
| Left / Right | Move piece |
| Up | Rotate clockwise |
| Down | Soft drop (+1 score per cell) |
| Space | Hard drop |
| R | Restart (after game over) |

## Requirements

- C++23 compiler (clang++ recommended)
- CMake 3.20+
- pkg-config
- raylib (system package)

### Fedora

```bash
sudo dnf install clang cmake pkg-config raylib-devel
```

### Ubuntu / Debian

```bash
sudo apt install clang cmake pkg-config libraylib-dev
```

## Build

```bash
cmake -B build
cmake --build build
```

Run the game:

```bash
./build/taytres
```

## Project Structure

```
include/
  block.hpp      # Active tetromino (movement, rotation, ghost)
  board.hpp      # Playfield state and collision
  game.hpp       # Game loop, scoring, level speed
  layout.hpp     # Screen and panel layout constants
  piece_bag.hpp  # 7-bag randomizer
  renderer.hpp   # Drawing (board, UI, game over)
  tetromino.hpp  # Tetromino shapes and colors
  timer.hpp      # Fall timer

src/
  main.cpp       # Entry point and raylib window loop
  block.cpp
  board.cpp
  game.cpp
  piece_bag.cpp
  renderer.cpp
  tetromino.cpp
```

## Scoring

| Lines cleared | Points |
|---------------|--------|
| 1 | 100 |
| 2 | 300 |
| 3 | 500 |
| 4 (Tetris) | 800 |

Level increases every 10 lines cleared. Fall speed gets faster with each level.

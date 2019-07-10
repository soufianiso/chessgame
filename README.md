# Simple Chess Game

A clean and simple chess game.

## Features

- Full chess gameplay with piece movement validation
- Clean modular architecture with separated concerns
- Arena-based memory management for fast allocation
- Simple graphical interface using Raylib
- Turn-based gameplay (White starts first)

## Requirements

- **GCC** compiler with C99 support
- **Make** build system
- **Linux** system with X11 support
- **OpenGL** development libraries

### Installing System Dependencies (Ubuntu/Debian)
```bash
sudo apt update
sudo apt install build-essential libgl1-mesa-dev libx11-dev
```

**Note**: Raylib is included in the project - no separate installation needed!

## Building and Running

### Debug Build (recommended for development)
```bash
make debug
./debug
```

### Release Build (optimized)
```bash
make release
./chess
```

### Clean Build Files
```bash
make clean        # Clean chess game binaries only
make clean-all    # Clean everything including Raylib
```

## How to Play

1. **Starting**: White pieces start at the bottom, black at the top
2. **Selecting**: Click on a piece to select it (highlighted in yellow)
3. **Moving**: Click on a valid destination square to move the piece
4. **Turn System**: Players alternate turns automatically
5. **Valid Moves**: The game enforces standard chess movement rules

## Controls

- **Mouse**: Click to select and move pieces
- **ESC**: Close the game

## Project Structure

```
chess/
├── main.c              # Main game loop and initialization
├── chess_types.h       # Data structures and constants
├── chess_game.h/c      # Game logic and move validation
├── chess_render.h/c    # Rendering functions
├── chess_input.h/c     # Input handling
├── arena-pass/         # Arena allocator library
│   ├── arena.h
│   └── arena.c
├── raylib/             # Raylib graphics library (self-contained)
│   ├── src/            # Raylib source code
│   └── ...
├── Makefile           # Build configuration
└── README.md          # This file
```


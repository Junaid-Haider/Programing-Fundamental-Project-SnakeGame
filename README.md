# Snake Game (C++ Console)

A classic Snake game built in C++ for the Windows console. The player steers a snake to eat fruit and grow longer while avoiding the walls and its own tail, with a colored game board, persistent score tracking, and an in-game leaderboard.

## Features

- Classic snake gameplay — eat fruit to grow, avoid walls and self-collision
- WASD and arrow key controls, with direction locking to prevent instant reversal into the snake's own body
- Colored console rendering using the Windows Console API
- Player name prompt with live score display during gameplay
- Score persistence across sessions via file I/O (`scores.txt`)
- Automatic top-3 highscore tracking, recalculated after every game (`highscores.txt`)
- In-game session timer (tracks total time played per round)
- Menu system: Start Game, View All Scores, View Highscores, Exit
- "Play again" loop so players can replay without restarting the program

## Tech Stack

- **Language:** C++
- **Platform:** Windows (console application)
- **APIs used:** Windows Console API (`windows.h`) for cursor control and colors, `conio.h` for real-time non-blocking keyboard input
- **File I/O:** `fstream` for reading/writing score data

## Concepts Demonstrated

- File handling (reading, writing, and appending text files)
- Real-time, non-blocking keyboard input handling inside a game loop
- Console manipulation via the Windows API (cursor positioning, text/background colors, cursor visibility)
- Arrays for managing variable-length data (snake tail segments)
- Enums for clean state/direction management
- Time tracking and elapsed-time calculation
- Simple ranking logic to maintain a top-3 highscore list from a growing score history

## How to Run

**Requirements:** Windows, and a C++ compiler (MinGW `g++` or MSVC). This project relies on `windows.h` and `conio.h`, so it will not compile on Linux/macOS without modification.

Compile:

```bash
g++ SnakeGame.cpp -o SnakeGame.exe
```

Run:

```bash
SnakeGame.exe
```

**Controls:**

| Key | Action |
|-----|--------|
| W / Up Arrow | Move up |
| S / Down Arrow | Move down |
| A / Left Arrow | Move left |
| D / Right Arrow | Move right |
| X / Esc | Quit |

## What I Learned

This project was a good hands-on introduction to working below the level of standard C++ console output — controlling cursor position, colors, and redraw timing directly through the Windows API instead of just printing text. Building the game loop around non-blocking input (`_kbhit`/`_getch`) instead of waiting for Enter was a useful contrast to typical beginner I/O patterns. Implementing score persistence also meant thinking about file I/O beyond simple read/write — appending new scores without overwriting history, then parsing that file back to compute a ranked top-3 list each time the game ends.
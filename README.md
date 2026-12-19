# Snake-Game-Bscs26063-Bscs26083

A console Snake game written in C++ with multiple levels, a computer player, wrap-around mode, and a saved high score table.

## Features

- **3 levels** loaded from text files; earn 100 more points to advance, finish level 3 to win
- **Normal food** (+10 points) and **special food** (+50 points, appears after every 4th food, disappears after 30 ticks)
- **Speed increases** after every 5 foods (9 speed levels)
- **Auto mode**: the computer plays using breadth-first search, with an optional "Safer AI" that avoids trapping itself
- **Wrap-around mode**: the border becomes passable and the snake exits one side and comes out the opposite side
- **Top 5 high scores** saved to `highscores.txt`
- **Settings menu**: wrap-around, colour on/off, snake style, safer AI, colour theme

## Requirements

- Windows (uses `<conio.h>` and `<windows.h>`)
- A C++ compiler: Visual Studio or MinGW
- A console that supports UTF-8 (for emoji in colour mode)

## Build and Run

**Visual Studio:** add `main.cpp` to a console project and run.
Keep `level1.txt`, `level2.txt` and `level3.txt` in the same folder as the program. If a level file is missing or invalid, the game falls back to a built-in level.

## Controls

| Key | Action |
| W / A / S / D | Move up / left / down / right |
| P | Pause / resume |
| Q | Quit current game |

## Custom Levels

Levels are plain text files, one character per cell:

| Symbol | Meaning |
| `#` | Wall (border or obstacle) |
| `.` | Free floor |
| `O` | Snake start (exactly one) |

Rules: the border must be fully `#`, all rows must be the same length, maximum size is 20 rows x 40 columns, at least 30 free cells, and two free cells to the left of `O`. Invalid levels are rejected with an error message.

## Project Files

| File | Purpose |
| `main.cpp` | Full game source |
| `level1.txt` - `level3.txt` | Level maps |
| `highscores.txt` | Saved scores (created automatically) |

## Known Limitations

- Windows only
- The AI targets only normal food
- Player names must be a single word

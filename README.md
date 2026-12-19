# Snake-Game-Bscs26063-Bscs26083

A terminal Snake game written in C++. It comes with custom levels, wrap-around walls, a saved high score table, and an auto-play mode.

## Features

- **3 levels** loaded from text files. You need 100 more points to move to the next one, and beating level 3 wins the game.
- **Normal & special food**: regular food gives +10 points. Every 4th pickup spawns special food for +50 points, which disappears after 30 ticks.
- **Speed scaling**: the game speeds up every 5 foods (9 speed levels total).
- **Auto mode**: a breadth-first search AI plays for you. You can also turn on "Safer AI" so it's less likely to box itself in.
- **Wrap-around mode**: removes wall collisions so the snake loops around to the opposite side of the screen.
- **High scores**: saves the top 5 scores to highscores.txt.
- **Settings**: toggle wrap-around, colors, safer AI, snake style, and color themes.

## Requirements

- Windows (uses <conio.h> and <windows.h>)
- Visual Studio 
- A console with UTF-8 support (needed for emojis in color mode)

## How to Run

**Visual Studio:** Add main.cpp to a console project and run it.
Keep level1.txt, level2.txt, and level3.txt in the same folder as the .exe file. If a file is missing or broken, the game uses a built-in fallback level instead.

## Controls

Use W, A, S, and D to move up, left, down, and right. Press P to pause or resume, and Q to quit the current game. 
For menus, just type the number and then hit Enter.

## Custom Levels

Levels are plain text grids with one character per cell:
Rules for valid levels:
- The outer border should be all #
- Every row has to be the same length
- Max size should be 20 rows by 40 columns
Invalid maps are rejected with an error message.

## Files

The entire game lives in main.cpp. The level maps are stored in level1.txt through level3.txt, and highscores.txt is created automatically to save the top scores.

## Limitations

- Windows only
- The AI only chases normal food
- Player names can't have spaces

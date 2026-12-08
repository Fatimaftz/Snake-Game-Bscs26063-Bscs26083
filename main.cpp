// ============================================================
//  SNAKE - Phase 1 (Foundation)          Console game, Windows
//  Simple version: global variables, plain arrays, plain ifs.
// ============================================================
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <conio.h>      // _kbhit, _getch
#include <windows.h>    // Sleep, SetConsoleCursorPosition
using namespace std;

// ---------- Constants ----------
const int ROWS = 15;                 // grid height
const int COLS = 30;                 // grid width
const int MAXLEN = 450;              // more than the board can ever hold
const int START_X = 5;               // head start column
const int START_Y = 7;               // head start row
const int FOOD_POINTS = 10;
const int BASE_DELAY = 200;          // milliseconds per tick at speed 1
const int SPEED_STEP = 20;           // how much faster each speed level is

// ---------- Global variables (shared by all functions) ----------
char grid[ROWS][COLS];               // the level: '#' wall, ' ' free
int snakeX[MAXLEN];                  // column of each segment (0 = head)
int snakeY[MAXLEN];                  // row of each segment
int length;                          // how many segments the snake has
int dx, dy;                          // direction wanted: (1,0) right, (-1,0) left, (0,-1) up, (0,1) down
int lastDx, lastDy;                  // direction used in the last move
int foodX, foodY;                    // food position
int score;
int speed;
bool gameOver;

// ---------- Screen helper ----------
void cursorHome() {                  // jump to top-left (no flicker)
    COORD pos = { 0, 0 };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void setCursor(bool visible) {       // show or hide the blinking cursor box
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 1;
    info.bVisible = visible;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}

// ---------- Step 7: the menu (MENU state) ----------
int main() {
    srand(time(0));
    int choice = -1;

    while (choice != 0) {
        cout << endl << "===== SNAKE =====" << endl;
        cout << "1. Play" << endl;
        cout << "0. Quit" << endl;
        cout << "Choice: ";

        if (!(cin >> choice)) {              // the user typed letters
            cin.clear();
            cin.ignore(10000, '\n');
            choice = -1;
            cout << "Please enter a number." << endl;
        }
        else if (choice == 1) {
            playGame();
        }
        else if (choice != 0) {
            cout << "Invalid choice." << endl;
        }
    }
    return 0;
}

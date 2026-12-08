//============================================================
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

// ---------- Step 1: the grid ----------
void buildGrid() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (r == 0 || r == ROWS - 1 || c == 0 || c == COLS - 1)
                grid[r][c] = '#';
            else
                grid[r][c] = ' ';
        }
    }
}

// ---------- Step 2: the snake ----------
void initSnake() {
    length = 3;
    for (int i = 0; i < length; i++) {
        snakeX[i] = START_X - i;     // body extends to the left of the head
        snakeY[i] = START_Y;
    }
    dx = 1;  dy = 0;                 // start moving right
    lastDx = 1;  lastDy = 0;
}

// Is the cell (x, y) part of the snake?
bool onSnake(int x, int y) {
    for (int i = 0; i < length; i++) {
        if (snakeX[i] == x && snakeY[i] == y)
            return true;
    }
    return false;
}

// ---------- Step 3: food ----------
void placeFood() {
    do {
        foodX = rand() % (COLS - 2) + 1;     // 1 to COLS-2, so never on a wall
        foodY = rand() % (ROWS - 2) + 1;     // 1 to ROWS-2
    } while (onSnake(foodX, foodY));         // try again if it is on the snake
}

// ---------- Step 4: keyboard input ----------
void readInput() {
    while (_kbhit()) {
        int key = _getch();
        if (key >= 'a' && key <= 'z')
            key = key - 32;                  // make it a capital letter

        // each key is ignored if it would reverse the snake
        if (key == 'W' && lastDy != 1) {         // up (not allowed while moving down)
            dx = 0;  dy = -1;
        }
        else if (key == 'S' && lastDy != -1) {   // down
            dx = 0;  dy = 1;
        }
        else if (key == 'A' && lastDx != 1) {    // left
            dx = -1;  dy = 0;
        }
        else if (key == 'D' && lastDx != -1) {   // right
            dx = 1;  dy = 0;
        }
    }
}

// ---------- Step 5: drawing (the ONLY function that prints the game) ----------
void drawGame() {
    cursorHome();
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (r == snakeY[0] && c == snakeX[0])
                cout << '@';                 // head
            else if (onSnake(c, r))
                cout << 'O';                 // body
            else if (r == foodY && c == foodX)
                cout << '*';                 // food
            else
                cout << grid[r][c];          // wall or empty
        }
        cout << endl;
    }
    cout << "Score: " << score << "   Length: " << length
         << "   Speed: " << speed << "      " << endl;
}

// ---------- Step 6: one whole game (PLAYING state) ----------
void playGame() {
    // reset everything for a new game
    buildGrid();
    initSnake();
    score = 0;
    speed = 1;
    gameOver = false;
    placeFood();
    system("cls");
    drawGame();

    while (!gameOver) {
        readInput();

        int newX = snakeX[0] + dx;           // where the head wants to go
        int newY = snakeY[0] + dy;

        if (grid[newY][newX] == '#' || onSnake(newX, newY)) {
            gameOver = true;                 // hit a wall or itself
        }
        else {
            bool ate = (newX == foodX && newY == foodY);
            if (ate)
                length++;                    // grow: the old tail is kept

            for (int i = length - 1; i >= 1; i--) {   // shift the body back
                snakeX[i] = snakeX[i - 1];
                snakeY[i] = snakeY[i - 1];
            }
            snakeX[0] = newX;                // new head
            snakeY[0] = newY;
            lastDx = dx;
            lastDy = dy;

            if (ate) {
                score = score + FOOD_POINTS;
                placeFood();
            }
            drawGame();
            Sleep(BASE_DELAY - (speed - 1) * SPEED_STEP);
        }
    }

    // GAME OVER state
    system("cls");
    cout << "GAME OVER" << endl;
    cout << "Score: " << score << endl;
    cout << "Length: " << length << endl;
    cout << "Press any key..." << endl;
    while (_kbhit()) _getch();               // throw away keys pressed while dying
    _getch();                                // wait for one new key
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

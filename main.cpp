#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <iomanip>
#include <fstream>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <conio.h>
#include <windows.h>
using namespace std;

const int MAXR= 20;
const int MAXC =40;
const int MAXLEN=MAXR *MAXC;
const int NUM_LEVELS =  3;
const int LEVEL_POINTS= 100;
const int MIN_FREE =30;
const int FOOD_POINTS=10;
const int SPECIAL_POINTS = 50;
const int SPECIAL_TICKS=  30;
const int BASE_DELAY =200;
const int SPEED_STEP= 20;
const int MAX_SPEED =  9;
const int MAXSCORES=5;
const int QUIT_CHOICE =5;
const int NAME_LEN= 20;
const char SCORE_FILE[] ="highscores.txt";

const char BOW_EMOJI[]= "\xF0\x9F\x8E\x80";
const char LIPSTICK_EMOJI[] ="\xF0\x9F\x92\x84";
const char SPARKLES[]="\xE2\x9C\xA8";
const char HEART_EMOJI[] =  "\xF0\x9F\x92\x96";

const int COL_EMPTY= 7;

int COL_HEAD =207;
int COL_BODY=223;
int COL_FOOD =  240;
int COL_SPECIAL= 240;
int COL_BORDER =95;
int COL_WRAP=159;
int COL_OBSTACLE = 80;
int COL_FLOOR= 240;
int COL_FLOOR2 =112;

const int NUM_THEMES=4;
const char* THEME_NAMES[NUM_THEMES] ={ "Barbie","Cotton Candy", "Lavender Dream","Coquette" };
const int THEMES[NUM_THEMES][9]= {
   {207, 223,240, 240, 95,95,  80, 240,112 },
  { 95,223, 240,240, 223, 223,95,  240, 112},
    { 223, 95,240, 240,80, 80,207, 240,112 },
   {207,223, 240, 240,207, 207, 95,240, 240}
};

const int NUM_STYLES =4;
const char* STYLE_NAMES[NUM_STYLES]= { "Solid pink", "Hearts","Flowers", "Sparkles"};
const char* HEAD_STR[NUM_STYLES] ={ "  ","\xF0\x9F\x92\x96", "\xF0\x9F\x8C\xB8","\xF0\x9F\x92\x96" };
const char* BODY_STR[NUM_STYLES]= {"  ", "\xF0\x9F\x92\x97","\xF0\x9F\x8C\xB7", "\xE2\x9C\xA8" };
const char PLAIN_HEAD= '@';
const char PLAIN_BODY ='o';

const int DIRX[4]={0, 1,0, -1 };
const int DIRY[4] ={-1,0, 1,0};

char grid[MAXR][MAXC];
int rows,cols;
int startX, startY;
char levelError[100];

int bodyX[MAXLEN];
int bodyY[MAXLEN];
int headIdx;
int length;
int dx,dy;
int lastDx, lastDy;

int foodX=-1, foodY = -1;
int specialX = -1,specialY= -1;
int specialTimer=0;

int score,speed, foodsEaten,levelNo, levelGoal;
bool gameOver, paused,autoMode, won;

bool wrapOn= false;
bool colourOn =true;
bool safeAI=true;
int styleNo =  0;
int themeNo= 0;

char hsName[MAXSCORES][NAME_LEN];
int hsScore[MAXSCORES];
int hsLevel[MAXSCORES];
int hsLength[MAXSCORES];
int hsCount =0;

void cursorHome(){
    COORD pos= { 0,0 };
   SetConsoleCursorPosition( GetStdHandle(STD_OUTPUT_HANDLE),pos );
}

void setCursor( bool visible ){
   CONSOLE_CURSOR_INFO info;
    info.dwSize= 1;
  info.bVisible =visible;
    SetConsoleCursorInfo(GetStdHandle( STD_OUTPUT_HANDLE ), &info);
}

void setColour(int attribute) {
  cout.flush();
   SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),attribute);
}

void applyTheme( int n){
    COL_HEAD=THEMES[n][0];
    COL_BODY =THEMES[n][1];
    COL_FOOD= THEMES[n][2];
    COL_SPECIAL = THEMES[n][3];
    COL_BORDER= THEMES[n][4];
    COL_WRAP =THEMES[n][5];
    COL_OBSTACLE=THEMES[n][6];
    COL_FLOOR =  THEMES[n][7];
    COL_FLOOR2=THEMES[n][8];
}

int wrapX(int x){
   if( !wrapOn ) return x;
    if(x<= 0) return cols -2;
  if( x >=cols-1 )return 1;
    return x;
}

int wrapY( int y ){
    if(!wrapOn)return y;
   if(y <=0) return rows- 2;
    if( y>= rows - 1) return 1;
   return y;
}

void makeDefaultLevel() {
   rows= 15;
    cols =30;
  for(int r=0; r<rows; r++){
        for( int c= 0; c <cols; c++ ){
           if(r== 0 || r ==rows-1 || c==0 || c == cols -1)
              grid[r][c]= '#';
            else
                grid[r][c] =' ';
        }
    }
   startX =5;
    startY=7;
}

bool loadLevel(int number){
    char fileName[30];
   sprintf( fileName,"level%d.txt", number );

    ifstream file(fileName);
  if( !file ){
        sprintf(levelError, "%s was not found",fileName);
       return false;
    }

    char temp[MAXR][MAXC];
   char line[200];
    int r=0;
  int width = 0;

    while( file.getline(line,200) ){
       int len= strlen(line);
        if(len >0 && line[len- 1] == '\r')
            len--;
      if(len== 0)
            continue;
        if( r >= MAXR){
           sprintf(levelError,"too many rows (maximum %d)", MAXR);
            return false;
        }
        if(len >MAXC){
            sprintf(levelError, "a row is too long (maximum %d)",MAXC);
          return false;
        }
        if( r== 0 )
            width=len;
        else if(len != width){
            sprintf(levelError,"row %d has a different length", r +1);
           return false;
        }
        for(int c= 0; c<len; c++)
            temp[r][c] =line[c];
        r++;
    }
    if( !file.eof() ){
        strcpy(levelError, "the file is damaged");
       return false;
    }
    if(r< 5 || width <8){
        strcpy(levelError,"the level is too small or empty");
        return false;
    }

    int starts=0, sx = 0,sy= 0, freeCells =0;
   for( int y=0; y< r; y++ ){
        for(int x =0; x <width; x++){
            char ch= temp[y][x];
            if(ch == 'O'){
               starts++;
                sx=x;
                sy = y;
            }
            else if( ch!='#' && ch != '.' && ch!= ' ' ){
                sprintf(levelError, "unknown symbol '%c' in row %d",ch, y+1);
                return false;
            }
            if(ch != '#')
               freeCells++;
        }
    }
    if(starts !=1){
        strcpy(levelError, "there must be exactly one start (O)");
       return false;
    }
    for(int x = 0; x<width; x++){
        if( temp[0][x]!='#' || temp[r-1][x] != '#' ){
            strcpy(levelError,"the top and bottom rows must be all #");
            return false;
        }
    }
    for( int y= 0; y < r; y++){
       if(temp[y][0] != '#' || temp[y][width-1]!= '#'){
            strcpy(levelError, "the left and right columns must be all #");
            return false;
        }
    }
    if(sx<2 || temp[sy][sx- 1] == '#' || temp[sy][sx -2]=='#'){
        strcpy(levelError, "no room for the snake body left of the start");
       return false;
    }
    if( freeCells< MIN_FREE ){
        strcpy(levelError,"not enough free cells");
        return false;
    }

    rows= r;
  cols =width;
    startX=sx;
    startY = sy;
   for(int y=0; y<rows; y++){
        for(int x =0; x< cols; x++){
            if(temp[y][x]== '#')
               grid[y][x] ='#';
            else
                grid[y][x]= ' ';
        }
    }
    return true;
}

int segmentX( int k){
   return bodyX[(headIdx-k + MAXLEN) % MAXLEN];
}

int segmentY(int k ){
    return bodyY[(headIdx - k +MAXLEN)% MAXLEN];
}

void initSnake(){
   length= 3;
    for(int i=0; i < length; i++){
        bodyX[i] =startX- (length -1 - i);
        bodyY[i]= startY;
    }
    headIdx = length-1;
   dx=1;  dy =0;
    lastDx = 1;  lastDy= 0;
}

bool onSnake(int x,int y){
   for(int k= 0; k<length; k++){
        if( segmentX(k)== x && segmentY(k) ==y )
            return true;
    }
    return false;
}

bool isFree( int x, int y){
    if(grid[y][x] =='#') return false;
    if( onSnake(x,y) ) return false;
    if(x==foodX && y == foodY) return false;
    if(x == specialX && y==specialY) return false;
   return true;
}

void placeFood() {
   for(int tries=0; tries< 1000; tries++){
        int x= rand()% cols;
        int y =rand() %rows;
        if( isFree(x, y) ){
           foodX= x;
            foodY =y;
            return;
        }
    }
    foodX=-1;
   foodY = -1;
}

void placeSpecial(){
    for( int tries = 0; tries <1000; tries++ ){
        int x =rand()% cols;
        int y= rand() % rows;
        if(isFree(x,y)){
            specialX= x;
            specialY =y;
            specialTimer = SPECIAL_TICKS;
           return;
        }
    }
}

void readInput() {
   while( _kbhit() ){
        int key= _getch();
        if(key>='a' && key <= 'z')
            key =key- 32;

        if(key == 'P'){
           paused= !paused;
        }
        else if( key=='Q' ){
            gameOver =true;
        }
        else if(!paused && !autoMode){
           if(key=='W' && lastDy != 1){
                dx=0;  dy = -1;
            }
            else if( key == 'S' && lastDy!=-1 ){
                dx = 0;  dy=1;
            }
            else if(key=='A' && lastDx != 1){
                dx= -1;  dy =0;
            }
            else if( key=='D' && lastDx !=-1 ){
               dx=1;  dy= 0;
            }
        }
    }
}

bool isBlocked( int x,int y ){
    if(x<0 || x >=cols || y< 0 || y>=rows) return true;
    if(grid[y][x] == '#') return true;
    return onSnake(x, y);
}

int bfsNextDirection(){
   bool visited[MAXR][MAXC];
    int firstDir[MAXR][MAXC];
    int queueX[MAXR *MAXC];
    int queueY[MAXR* MAXC];
    int front=0, back = 0;

    for(int y= 0; y <rows; y++)
       for( int x=0; x<cols; x++ )
            visited[y][x] =false;

    int headX= segmentX(0);
    int headY =segmentY(0);

    queueX[back]= headX;
    queueY[back] =headY;
    back++;
    visited[headY][headX]=true;

    while(front <back){
        int x=queueX[front];
       int y = queueY[front];
        front++;

        if( x== foodX && y ==foodY )
            return firstDir[y][x];

        for(int d=0; d< 4; d++){
           int nx =wrapX(x + DIRX[d]);
            int ny= wrapY(y+DIRY[d]);
            if( isBlocked(nx, ny) || visited[ny][nx] )
                continue;
            visited[ny][nx]=true;
           if(x ==headX && y== headY)
                firstDir[ny][nx] =d;
            else
                firstDir[ny][nx]= firstDir[y][x];
            queueX[back]=nx;
            queueY[back] = ny;
           back++;
        }
    }
    return -1;
}

int anySafeMove() {
   for(int d= 0; d<4; d++){
        if( !isBlocked(wrapX(segmentX(0)+DIRX[d]), wrapY(segmentY(0) + DIRY[d])) )
            return d;
    }
    return -1;
}

bool safeAfterMove(int d){
   int nx= wrapX(segmentX(0) + DIRX[d]);
    int ny =wrapY(segmentY(0)+DIRY[d]);
    if(isBlocked(nx,ny))
        return false;

    bool ate= (nx == foodX && ny == foodY) || (nx==specialX && ny ==specialY);

    bool blocked[MAXR][MAXC];
   bool visited[MAXR][MAXC];
    for( int y=0; y<rows; y++ ){
        for(int x =0; x < cols; x++){
            blocked[y][x]= (grid[y][x]=='#');
            visited[y][x] =false;
        }
    }
    for(int k=0; k <length; k++)
       blocked[segmentY(k)][segmentX(k)] = true;

    int tailX,tailY;
    if( ate ){
        tailX= segmentX(length-1);
        tailY =segmentY(length - 1);
    }
    else{
       blocked[segmentY(length -1)][segmentX(length-1)] = false;
        tailX = segmentX(length-2);
        tailY=segmentY(length - 2);
    }

    int queueX[MAXR* MAXC];
    int queueY[MAXR *MAXC];
   int front=0, back = 0;
    queueX[back] =nx;
    queueY[back]= ny;
    back++;
    visited[ny][nx]=true;

    while(front< back){
       int x =queueX[front];
        int y= queueY[front];
        front++;
        for(int k=0; k<4; k++){
            int ax=wrapX(x + DIRX[k]);
           int ay = wrapY(y+DIRY[k]);
            if( ax== tailX && ay ==tailY )
                return true;
            if(blocked[ay][ax] || visited[ay][ax])
                continue;
            visited[ay][ax] =true;
           queueX[back]= ax;
            queueY[back] =ay;
            back++;
        }
    }
    return false;
}

void chooseAutoDirection(){
    int d= bfsNextDirection();

    if( safeAI ){
       if(d !=-1 && !safeAfterMove(d))
            d = -1;
        if(d== -1){
            int bestDist=100000;
            for(int k = 0; k<4; k++){
               int nx= wrapX(segmentX(0)+ DIRX[k]);
                int ny =wrapY(segmentY(0) +DIRY[k]);
                if( !isBlocked(nx, ny) && safeAfterMove(k) ){
                    int dist= abs(nx-foodX) + abs(ny - foodY);
                    if(dist < bestDist){
                        bestDist =dist;
                       d=k;
                    }
                }
            }
        }
    }
    if( d==-1 )
       d = anySafeMove();
    if(d != -1){
        dx=DIRX[d];
        dy = DIRY[d];
    }
}

void drawGame() {
   cursorHome();
    int current= -1;
    for(int r=0; r< rows; r++){
        for( int c= 0; c <cols; c++ ){
            char ch;
           int attribute;
            bool wall =false;
            bool border= (r==0 || r == rows-1 || c==0 || c == cols -1);

            bool isHead=false, isBody = false, isFood= false, isSpecial =false;

            if( r==segmentY(0) && c == segmentX(0) ){
               isHead= true;
                ch =PLAIN_HEAD;
                attribute = COL_HEAD;
            }
            else if(onSnake(c,r)){
                isBody =true;
                ch= PLAIN_BODY;
               attribute = COL_BODY;
            }
            else if(r == foodY && c==foodX){
                isFood=true;
                ch = '*';
                attribute= COL_FOOD;
            }
            else if( r== specialY && c == specialX ){
               isSpecial = true;
                ch = '$';
                attribute=COL_SPECIAL;
            }
            else if(grid[r][c]== '#'){
                wall =true;
                if(border && wrapOn){
                    ch= ':';
                   attribute =COL_WRAP;
                }
                else if( border ){
                    ch = '#';
                    attribute= COL_BORDER;
                }
                else{
                    ch ='#';
                    attribute = COL_OBSTACLE;
                }
            }
            else{
               ch= ' ';
                attribute =((r + c)%2 == 0) ? COL_FLOOR : COL_FLOOR2;
            }

            if(colourOn){
                if(attribute !=current){
                    setColour(attribute);
                   current= attribute;
                }
                if( isHead )
                    cout <<HEAD_STR[styleNo];
                else if(isBody)
                    cout<< BODY_STR[styleNo];
                else if(isFood)
                    cout << BOW_EMOJI;
                else if(isSpecial)
                   cout << LIPSTICK_EMOJI;
                else{
                    if(wall && !(border && wrapOn))
                        ch= ' ';
                    cout<< ch <<' ';
                }
            }
            else{
               cout << ch;
            }
        }
        if(colourOn && current!= COL_EMPTY){
            setColour(COL_EMPTY);
            current =COL_EMPTY;
        }
        cout<< '\n';
    }
    if( colourOn )
       setColour(COL_EMPTY);
    cout << "Score: " <<score<< "   Length: " << length
         <<"   Speed: " << speed <<"   Level: " << levelNo
         << "   Goal: " <<levelGoal << "   Wrap: " <<(wrapOn ? "ON " : "OFF")
         << "      " <<endl;
    if(paused)
        cout <<"** PAUSED - press P to continue **            "<< endl;
    else if( autoMode )
       cout << "AUTO MODE - P pause, Q quit                   " << endl;
    else
        cout<< "W/A/S/D move, P pause, Q quit                 " <<endl;
    cout.flush();
}

void swapScores(int i,int j){
   char tempName[NAME_LEN];
    int tempNum;
    strcpy(tempName, hsName[i]);
    strcpy(hsName[i],hsName[j]);
    strcpy(hsName[j], tempName);
   tempNum= hsScore[i];   hsScore[i] =hsScore[j];   hsScore[j]=tempNum;
    tempNum = hsLevel[i];   hsLevel[i]= hsLevel[j];   hsLevel[j] =tempNum;
    tempNum=hsLength[i];  hsLength[i] = hsLength[j]; hsLength[j]= tempNum;
}

void sortScores(){
    for( int pass=0; pass < hsCount -1; pass++ ){
        for(int i= 0; i<hsCount - 1 - pass; i++){
           if(hsScore[i] <hsScore[i+1])
                swapScores(i, i + 1);
        }
    }
}

void loadScores() {
   hsCount= 0;
    ifstream file(SCORE_FILE);
    if(!file)
        return;

    char name[NAME_LEN];
    int sc,lv, ln;
   bool damaged =false;

    while(hsCount < MAXSCORES && (file>> setw(NAME_LEN) >>name >> sc >>lv >> ln)){
        if( sc<0 || lv < 1 || ln< 1 ){
            damaged= true;
            break;
        }
        strcpy(hsName[hsCount], name);
       hsScore[hsCount] =sc;
        hsLevel[hsCount]= lv;
        hsLength[hsCount]= ln;
        hsCount++;
    }
    if(!damaged && hsCount<MAXSCORES && !file.eof())
        damaged=true;
    if( damaged ){
       cout<< "The high score file is damaged. Starting a new table." << endl;
        hsCount= 0;
        return;
    }
    sortScores();
}

bool saveScores(){
    ofstream file(SCORE_FILE);
   if( !file )
        return false;
    for(int i=0; i <hsCount; i++)
        file << hsName[i]<< " " << hsScore[i] <<" " << hsLevel[i] << " " <<hsLength[i] << endl;
    return true;
}

bool qualifies( int sc ){
    if(sc<= 0) return false;
   if(hsCount < MAXSCORES) return true;
    return sc >hsScore[hsCount-1];
}

void addScore(const char name[], int sc,int lv, int ln){
    int pos;
    if(hsCount< MAXSCORES){
       pos =hsCount;
        hsCount++;
    }
    else{
        pos= MAXSCORES -1;
    }
    strcpy(hsName[pos],name);
    hsScore[pos] = sc;
   hsLevel[pos]= lv;
    hsLength[pos] =ln;
    while( pos > 0 && hsScore[pos] >hsScore[pos-1] ){
        swapScores(pos,pos - 1);
        pos--;
    }
}

void showScores(){
   system("cls");
    cout <<"===== " << SPARKLES << " HIGH SCORES " << SPARKLES <<" =====" << endl;
    if(hsCount == 0){
        cout<< "No scores yet." <<endl;
    }
    else{
       cout << left;
        cout <<setw(5) << "No." << setw(22) <<"Name" << setw(8) << "Score"
             << setw(8)<< "Level" << "Length" <<endl;
        for(int i=0; i< hsCount; i++){
            cout<< setw(5) << i+1 << setw(22) << hsName[i] << setw(8) << hsScore[i]
                 << setw(8) <<hsLevel[i] << hsLength[i] << endl;
        }
        cout << right;
    }
    cout <<endl << "Press any key..." << endl;
   while(_kbhit()) _getch();
    _getch();
}

void playGame(int startLevel, bool autoOn) {
   autoMode =autoOn;
    levelNo= startLevel;

    if( !loadLevel(levelNo) ){
        cout << "Level " << levelNo << " could not be loaded: " <<levelError << "." << endl;
        cout <<"Using the built-in level instead. Press any key..." << endl;
        while( _kbhit() ) _getch();
       _getch();
        makeDefaultLevel();
    }
    initSnake();
    score= 0;
    speed =1;
    foodsEaten=0;
    levelGoal = LEVEL_POINTS;
    paused= false;
    gameOver =false;
    won = false;
    foodX=-1;  foodY = -1;
    specialX = -1;  specialY= -1;  specialTimer=0;
    placeFood();
    system("cls");
    setCursor(false);
    drawGame();

    while( !gameOver ){
       readInput();
        if(gameOver)
            break;

        if(paused){
            drawGame();
           Sleep(100);
            continue;
        }

        if( autoMode )
            chooseAutoDirection();

        int newX= wrapX(segmentX(0)+ dx);
        int newY =wrapY(segmentY(0) +dy);

        if( grid[newY][newX]=='#' || onSnake(newX, newY) ){
           gameOver = true;
        }
        else{
            bool ateFood= (newX ==foodX && newY== foodY);
            bool ateSpecial = (newX==specialX && newY == specialY);
            bool ate =ateFood || ateSpecial;
            if(ate)
                length++;

            headIdx= (headIdx +1)% MAXLEN;
           bodyX[headIdx] = newX;
            bodyY[headIdx]=newY;
            lastDx =dx;
            lastDy= dy;

            if(specialX>= 0){
                specialTimer--;
                if( specialTimer <=0 ){
                   specialX = -1;
                    specialY= -1;
                }
            }

            if(ateFood){
                score=score + FOOD_POINTS;
                foodsEaten++;
                placeFood();
                if( foodsEaten % 4 ==0 && specialX< 0 )
                   placeSpecial();
            }
            if(ateSpecial){
                score = score+SPECIAL_POINTS;
                foodsEaten++;
                specialX=-1;
                specialY = -1;
            }
            if(ate && foodsEaten%5 == 0 && speed <MAX_SPEED)
                speed++;

            if( score>= levelGoal ){
               levelNo++;
                if(levelNo >NUM_LEVELS){
                    levelNo--;
                    won= true;
                    gameOver =true;
                }
                else if(!loadLevel(levelNo)){
                    system("cls");
                   cout << "Level " << levelNo << " could not be loaded: " << levelError << "." << endl;
                    cout << "The game ends here." << endl;
                    Sleep(2000);
                    levelNo--;
                    won =false;
                    gameOver= true;
                }
                else{
                    initSnake();
                    foodX=-1;  foodY = -1;
                    specialX = -1;  specialY= -1;
                    placeFood();
                    levelGoal= score +LEVEL_POINTS;
                   system("cls");
                    cout << SPARKLES << " LEVEL " << levelNo << " " << SPARKLES << endl;
                    Sleep(1500);
                    system("cls");
                }
            }

            if(!gameOver){
               drawGame();
                Sleep(BASE_DELAY- (speed -1) *SPEED_STEP);
            }
        }
    }

    setColour(COL_EMPTY);
   setCursor(true);
    system("cls");
    if( won )
        cout << "Clock it, queen! You did it! " << HEART_EMOJI << endl;
    else
        cout<< "Try again, queen " << HEART_EMOJI <<endl;
    cout << "Score: " <<score << endl;
    cout <<"Length: " << length << endl;
    cout << "Level: " << levelNo << endl;
    while(_kbhit()) _getch();

    if( !autoMode && qualifies(score) ){
       char name[NAME_LEN];
        cout << endl << "New high score! Enter your name (no spaces): ";
        if( !(cin >> setw(NAME_LEN) >> name) ){
            cin.clear();
            cin.ignore(10000, '\n');
            strcpy(name,"Player");
        }
        addScore(name, score,levelNo, length);
        if(!saveScores())
           cout << "Could not save the high score file." << endl;
    }
    cout << endl << "Press any key..." << endl;
    while( _kbhit() ) _getch();
    _getch();
}

int readNumber(){
    int value;
   if( !(cin >> value) ){
        if(cin.eof())
            return QUIT_CHOICE;
        cin.clear();
        cin.ignore(10000,'\n');
        return -1;
    }
    return value;
}

void showSettings() {
   int choice= -1;
    while( choice !=0 ){
        system("cls");
        cout << "===== " << SPARKLES << " SETTINGS " << SPARKLES << " =====" << endl;
        cout << "1. Wrap-around mode: " << (wrapOn ? "ON" : "OFF") << endl;
       cout << "2. Colour display:   " << (colourOn ? "ON" : "OFF") << endl;
        cout << "3. Snake style:      " << STYLE_NAMES[styleNo]
             << "  (" << styleNo+1 << " of " << NUM_STYLES << ")" << endl;
        cout << "4. Safer AI:         " << (safeAI ? "ON" : "OFF") << endl;
        cout << "5. Theme:            " << THEME_NAMES[themeNo]
             << "  (" << themeNo + 1 << " of " << NUM_THEMES << ")" << endl;
        cout << "0. Back" << endl;
        cout << "Choice: ";
        choice= readNumber();
        if(cin.eof())
           return;
        if(choice ==1)
            wrapOn =!wrapOn;
        else if( choice== 2 )
            colourOn= !colourOn;
        else if(choice == 3)
            styleNo= (styleNo +1) % NUM_STYLES;
        else if(choice==4)
            safeAI = !safeAI;
        else if(choice == 5){
           themeNo = (themeNo+1)% NUM_THEMES;
            applyTheme(themeNo);
        }
        else if( choice!= 0 ){
            cout << "Invalid choice. Press any key..." << endl;
            while(_kbhit()) _getch();
            _getch();
        }
    }
}
int main(){
    SetConsoleOutputCP(CP_UTF8);
   applyTheme(themeNo);
    srand(time(0));
    loadScores();
    int choice= -1;

    while(choice !=QUIT_CHOICE){
        cout << endl << "===== " << SPARKLES << " SNAKE " << SPARKLES << " =====" << endl;
        cout << "1. Play" << endl;
       cout << "2. Auto mode (computer plays)" << endl;
        cout << "3. Choose level" << endl;
        cout << "4. High scores" << endl;
        cout << "5. Quit" << endl;
        cout << "6. Settings (wrap-around, colour, snake style, safer AI, theme)" << endl;
        cout << "Choice: ";
        choice =readNumber();
        if( choice== 1 ){
            playGame(1,false);
        }
        else if(choice ==2){
            playGame(1, true);
        }
        else if(choice==3){
           cout << "Level (1-" << NUM_LEVELS << "): ";
            int lv= readNumber();
            if(lv < 1 || lv >NUM_LEVELS)
                cout << "Invalid level." << endl;
            else
                playGame(lv, false);
        }
        else if( choice== 4 ){
            showScores();
        }
        else if(choice == 6){
            showSettings();
        }
        else if(choice !=QUIT_CHOICE){
           cout << "Invalid choice. Please enter a number from the menu." << endl;
        }
    }
    setColour(COL_EMPTY);
    return 0;
}
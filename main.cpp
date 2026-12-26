#include <iostream>
#include <windows.h>
#include <random>
using namespace std;

const int N = 16;
int field[N][N];

struct sn
{
    int xpos = 0, dx = 1;
    int ypos = 0, dy = 0;
    int len = 1;
};

mt19937 rng(random_device{}());

void hideCursor()
{
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;     
    info.bVisible = FALSE; 
    SetConsoleCursorInfo(consoleHandle, &info);
}

void showCursor()
{
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;    
    info.bVisible = TRUE; 
    SetConsoleCursorInfo(consoleHandle, &info);
}

void placeapple()
{
    int x, y;
    x = rng() % N;
    y = rng() % N;
    while (field[y][x] != 0)
        ;
    field[y][x] = -1;
}
void draw()
{
    COORD pos = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos); // redraw in place
    for (auto &row : field)
    {
        for (int c : row)
        {
            cout << (c > 0 ? "O " : c == -1 ? "@ "
                                            : ". ");
        }
        cout << '\n';
    }
    cout << flush;
}
void chgarr(sn &snake)
{
    // change the field
    for (auto &x : field)
    {
        for (int &z : x)
        {
            if (z > 0)
                z--;
        }
    }
    field[snake.ypos][snake.xpos] = snake.len;
    draw();
}
bool step(sn &snake)
{
    // check for valid step
    snake.xpos += snake.dx;
    snake.ypos += snake.dy;
    if (snake.xpos < 0 || snake.xpos >= N || snake.ypos < 0 || snake.ypos >= N)
        return false;
    if (field[snake.ypos][snake.xpos] > 0)
        return false;
    if (field[snake.ypos][snake.xpos] == -1)
    {
        snake.len++;
        placeapple();
    }
    return true;
}
int main()
{
    hideCursor();
    sn snake;
    field[snake.ypos][snake.xpos] = snake.len;
    for (int i = 0; i < 5; i++)
        placeapple();
    bool run = true;
    system("cls");
    draw();
    while (run)
    {
        // get user input
        if (GetAsyncKeyState('W') && snake.dy == 0)
        {
            snake.dy = -1;
            snake.dx = 0;
        }
        else if (GetAsyncKeyState('A') && snake.dx == 0)
        {
            snake.dx = -1;
            ;
            snake.dy = 0;
        }
        else if (GetAsyncKeyState('D') && snake.dx == 0)
        {
            snake.dx = 1;
            snake.dy = 0;
        }
        else if (GetAsyncKeyState('S') && snake.dy == 0)
        {
            snake.dy = 1;
            snake.dx = 0;
        }
        else if (GetAsyncKeyState(VK_ESCAPE))
        {
            run = false;
        }
        if (step(snake))
        {
            chgarr(snake);
        }
        else
        {
            cout << "you lost:( good luck next time ;)" << endl
                 << "your score is : " << snake.len;
            showCursor();
            break;
        }
        Sleep(150);
    }
    return 0;
}
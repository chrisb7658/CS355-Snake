#include <stdio.h>
#include <stdlib.h>
#include <curses.h>
#include <time.h>
#include <unistd.h>
#include <signal.h>

#define WIDTH 40
#define HEIGHT 20

#define WIDTH 40
#define HEIGHT 20

int snakeX[400];
int snakeY[400];
int length;

int foodX, foodY;
int direction;

volatile sig_atomic_t running = 1;

void drawBoard()
{
    int x, y;

    for (y = 0; y <= HEIGHT + 1; y++)
    {
        for (x = 0; x <= WIDTH + 1; x++)
        {
            if (y == 0 || y == HEIGHT + 1 ||
                x == 0 || x == WIDTH + 1)
            {
                mvaddch(y, x, '#');
            }
        }
    }
}

void drawSnake()
{
    int i;

    for (i = 0; i < length; i++)
    {
        mvaddch(snakeY[i], snakeX[i], 'O');
    }
}

void resetGame()
{
    length = 3;
    direction = KEY_RIGHT;

    snakeX[0] = 20;
    snakeY[0] = 10;

    snakeX[1] = 19;
    snakeY[1] = 10;

    snakeX[2] = 18;
    snakeY[2] = 10;

    createFood();
}

void createFood()
{
    int i;
    int valid;

    do
    {
        valid = 1;

        foodX = rand() % WIDTH + 1;
        foodY = rand() % HEIGHT + 1;

        for (i = 0; i < length; i++)
        {
            if (snakeX[i] == foodX && snakeY[i] == foodY)
                valid = 0;
        }

    } while (valid == 0);
}

int main()
{
    initscr();
    noecho();
    curs_set(0);

    drawBoard();

    mvprintw(HEIGHT + 3, 0, "Press any key to exit.");
    refresh();

    getch();
    endwin();

    return 0;
}

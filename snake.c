
#include <stdio.h>
#include <curses.h>

#define WIDTH 20
#define HEIGHT 20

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

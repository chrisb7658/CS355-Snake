#include <stdio.h>
#include <stdlib.h>
#include <curses.h>
#include <time.h>
#include <unistd.h>
#include <signal.h>

// Chris - Adjustable board dimensions
int WIDTH = 40;
int HEIGHT = 20;

// Ryan and Chris - Store snake coordinates and length
int snakeX[1800];
int snakeY[1800];
int length;

// Ryan - Food position and snake direction
int foodX, foodY;
int direction;

// Ryan - Store obstacle positions
int obstacleX[100];
int obstacleY[100];
int obstacleCount;

volatile sig_atomic_t running = 1;

// Ryan - Stop the game when CTRL+C is pressed
void stopGame(int sig)
{
    running = 0;
}

// Chris - Draw the border around the game board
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

// Ryan - Generate random obstacles without overlapping
void createObstacles()
{
    int i, j;
    int valid;

    for (i = 0; i < obstacleCount; i++)
    {
        do
        {
            valid = 1;

            obstacleX[i] = rand() % WIDTH + 1;
            obstacleY[i] = rand() % HEIGHT + 1;

            // Check snake position
            for (j = 0; j < length; j++)
            {
                if (snakeX[j] == obstacleX[i] &&
                    snakeY[j] == obstacleY[i])
                {
                    valid = 0;
                }
            }

            // Check other obstacles
            for (j = 0; j < i; j++)
            {
                if (obstacleX[j] == obstacleX[i] &&
                    obstacleY[j] == obstacleY[i])
                {
                    valid = 0;
                }
            }

        } while (valid == 0);
    }
}

// Ryan - Draw obstacles on the board
void drawObstacles()
{
    int i;

    for (i = 0; i < obstacleCount; i++)
    {
        mvaddch(obstacleY[i], obstacleX[i], '#');
    }
}

// Ryan - Generate food away from the snake and obstacles
void createFood()
{
    int i;
    int valid;

    do
    {
        valid = 1;

        foodX = rand() % WIDTH + 1;
        foodY = rand() % HEIGHT + 1;

        // Check snake position
        for (i = 0; i < length; i++)
        {
            if (snakeX[i] == foodX &&
                snakeY[i] == foodY)
            {
                valid = 0;
            }
        }

        // Check obstacle position
        for (i = 0; i < obstacleCount; i++)
        {
            if (obstacleX[i] == foodX &&
                obstacleY[i] == foodY)
            {
                valid = 0;
            }
        }

    } while (valid == 0);
}

// Ryan - Draw the snake
// Chris - Add green color to the snake
void drawSnake()
{
    int i;

    attron(COLOR_PAIR(1));

    for (i = 0; i < length; i++)
    {
        mvaddch(snakeY[i], snakeX[i], 'O');
    }

    attroff(COLOR_PAIR(1));
}

// Ryan - Reset the game, snake, food and obstacles
// Chris - Adjust the starting position based on board size
void resetGame()
{
    length = 3;
    direction = KEY_RIGHT;

    snakeX[0] = WIDTH / 2;
    snakeY[0] = HEIGHT / 2;

    snakeX[1] = WIDTH / 2 - 1;
    snakeY[1] = HEIGHT / 2;

    snakeX[2] = WIDTH / 2 - 2;
    snakeY[2] = HEIGHT / 2;

    createObstacles();
    createFood();
}

// Chris - Difficulty selection and board size
// Ryan - Obstacle count for each difficulty
void selectDifficulty()
{
    int choice;

    clear();

    mvprintw(3, 10, "Select Difficulty");
    mvprintw(5, 10, "1. Easy");
    mvprintw(6, 10, "2. Medium");
    mvprintw(7, 10, "3. Hard");

    refresh();

    nodelay(stdscr, FALSE);

    do
    {
        choice = getch();

    } while (choice != '1' && choice != '2' && choice != '3');

    if (choice == '1')
    {
        WIDTH = 60;
        HEIGHT = 30;
        obstacleCount = 5;
    }
    else if (choice == '2')
    {
        WIDTH = 50;
        HEIGHT = 25;
        obstacleCount = 10;
    }
    else
    {
        WIDTH = 40;
        HEIGHT = 20;
        obstacleCount = 15;
    }

    nodelay(stdscr, TRUE);
}

// Ryan and Chris - Set up and run the Snake game
int main()
{
    int i;
    int nextX, nextY;
    int gameOver;
    int score;
    int key;
    int eating;

    srand(time(NULL));

    signal(SIGINT, stopGame);

    // Ryan and Chris - Set up the terminal
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);

    // Chris - Set up snake and food colors
    start_color();
    init_pair(1, COLOR_GREEN, COLOR_BLACK);
    init_pair(2, COLOR_RED, COLOR_BLACK);

    // Ryan - Start screen
    while (running)
    {
        clear();

        mvprintw(5, 15, "SNAKE GAME");
        mvprintw(8, 10, "Press ENTER to start");
        mvprintw(10, 10, "Press CTRL+C to exit");

        refresh();

        key = getch();

        if (key == '\n' || key == KEY_ENTER || key == '\r')
            break;

        usleep(50000);
    }

    // Ryan and Chris - Start a new round
    while (running)
    {
        // Chris - Select difficulty before each round
        selectDifficulty();

        if (!running)
            break;

        resetGame();

        score = 0;
        gameOver = 0;

        // Ryan - Game loop
        // Chris - Winning length condition
        while (running && gameOver == 0 && length < WIDTH + HEIGHT + 2)
        {
            // Ryan - Keyboard controls
            key = getch();

            if (key == KEY_UP && direction != KEY_DOWN)
                direction = KEY_UP;

            else if (key == KEY_DOWN && direction != KEY_UP)
                direction = KEY_DOWN;

            else if (key == KEY_LEFT && direction != KEY_RIGHT)
                direction = KEY_LEFT;

            else if (key == KEY_RIGHT && direction != KEY_LEFT)
                direction = KEY_RIGHT;

            // Ryan - Calculate the next snake position
            nextX = snakeX[0];
            nextY = snakeY[0];

            if (direction == KEY_UP)
                nextY--;

            else if (direction == KEY_DOWN)
                nextY++;

            else if (direction == KEY_LEFT)
                nextX--;

            else if (direction == KEY_RIGHT)
                nextX++;

            eating = (nextX == foodX && nextY == foodY);

            // Ryan - Check wall collisions
            if (nextX <= 0 || nextX > WIDTH ||
                nextY <= 0 || nextY > HEIGHT)
            {
                gameOver = 1;
            }

            // Ryan - Check obstacle collisions
            for (i = 0; i < obstacleCount; i++)
            {
                if (nextX == obstacleX[i] &&
                    nextY == obstacleY[i])
                {
                    gameOver = 1;
                }
            }

            // Ryan - Check snake body collisions
            for (i = 0; i < length; i++)
            {
                if (snakeX[i] == nextX &&
                    snakeY[i] == nextY)
                {
                    if (eating || i != length - 1)
                        gameOver = 1;
                }
            }

            // Ryan - Handle snake growth and movement
            if (gameOver == 0)
            {
                if (eating)
                {
                    length++;
                    score++;
                }

                // Move body
                for (i = length - 1; i > 0; i--)
                {
                    snakeX[i] = snakeX[i - 1];
                    snakeY[i] = snakeY[i - 1];
                }

                // Move head
                snakeX[0] = nextX;
                snakeY[0] = nextY;

                if (eating)
                    createFood();
            }

            // Ryan and Chris - Draw the game
            clear();

            drawBoard();
            drawObstacles();

            // Chris - Display food in red
            attron(COLOR_PAIR(2));
            mvaddch(foodY, foodX, '*');
            attroff(COLOR_PAIR(2));

            drawSnake();

            mvprintw(HEIGHT + 2, 0, "Score: %d", score);
            mvprintw(HEIGHT + 3, 0, "Obstacles: %d", obstacleCount);

            refresh();

            usleep(250000);
        }

        if (!running)
            break;

        // Ryan - Game over screen
        nodelay(stdscr, TRUE);

        clear();

        // Chris - Display the win or lose message
        if (length >= WIDTH + HEIGHT + 2)
            mvprintw(5, 15, "YOU WIN!");
        else
            mvprintw(5, 15, "GAME OVER!");

        mvprintw(7, 15, "Final Score: %d", score);
        mvprintw(10, 10, "Press ENTER to play again");
        mvprintw(12, 10, "Press CTRL+C to exit");

        refresh();

        // Ryan - Wait for the player to restart
        while (running)
        {
            key = getch();

            if (key == '\n' || key == KEY_ENTER || key == '\r')
                break;

            usleep(50000);
        }
    }

    // Restore terminal
    endwin();

    return 0;
}

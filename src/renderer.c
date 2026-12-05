
#include "renderer.h"

#include <stdio.h>
#include <math.h>
#include <windows.h>

void init_renderer(void)
{
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    DWORD mode = 0;

    if (GetConsoleMode(console, &mode))
    {
        SetConsoleMode(
            console,
            mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING
        );
    }

    // Hide cursor and clear terminal
    printf("\033[?25l");
    printf("\033[2J");
}

void render_game(
    Ball balls[],
    int count,
    int collisions,
    bool paused
)
{
    char screen[SCREEN_HEIGHT][SCREEN_WIDTH + 1];

    // Empty screen
    for (int y = 0; y < SCREEN_HEIGHT; y++)
    {
        for (int x = 0; x < SCREEN_WIDTH; x++)
            screen[y][x] = ' ';

        screen[y][SCREEN_WIDTH] = '\0';
    }

    // Arena boundaries
    for (int x = 0; x < SCREEN_WIDTH; x++)
    {
        screen[0][x] = '#';
        screen[SCREEN_HEIGHT - 4][x] = '#';
    }

    for (int y = 0; y <= SCREEN_HEIGHT - 4; y++)
    {
        screen[y][0] = '#';
        screen[y][SCREEN_WIDTH - 1] = '#';
    }

    // Draw balls
    for (int i = 0; i < count; i++)
    {
        int x = (int)roundf(balls[i].x);
        int y = (int)roundf(balls[i].y);

        if (x > 0 && x < SCREEN_WIDTH - 1 &&
            y > 0 && y < SCREEN_HEIGHT - 4)
        {
            screen[y][x] = 'O';
        }
    }

    // Move cursor to top
    printf("\033[H");

    // Display arena
    for (int y = 0; y < SCREEN_HEIGHT - 3; y++)
        printf("%s\n", screen[y]);

    printf("\n");
    printf("Balls: %d | Collisions: %d\n",
           count, collisions);

    printf("Controls: SPACE = Pause | R = Reset | Q = Quit\n");

    if (paused)
        printf("\n           GAME PAUSED\n");
    else
        printf("\n           GAME RUNNING\n");

    fflush(stdout);
}

void close_renderer(void)
{
    // Show cursor and reset formatting
    printf("\033[0m");
    printf("\033[?25h");
    printf("\nGame closed.\n");
}

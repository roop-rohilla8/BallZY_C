
#include <stdio.h>
#include <stdbool.h>
#include <conio.h>
#include <windows.h>

#include "ball.h"
#include "physics.h"
#include "renderer.h"

#define BALL_COUNT 5
#define ARENA_WIDTH SCREEN_WIDTH
#define ARENA_HEIGHT SCREEN_HEIGHT

Ball balls[BALL_COUNT];

bool paused = false;
bool running = true;

int collision_count = 0;

// Initialize all balls
void reset_game(void)
{
    init_ball(&balls[0], 8, 5,  12,  8, 1);
    init_ball(&balls[1], 20, 8, -10,  9, 1);
    init_ball(&balls[2], 32, 4,   8, 11, 1);
    init_ball(&balls[3], 45, 12, -9, -8, 1);
    init_ball(&balls[4], 58, 7, -12,  6, 1);

    collision_count = 0;
}

// Handle keyboard input
void handle_input(void)
{
    if (!_kbhit())
        return;

    int key = _getch();

    switch (key)
    {
        case 'q':
        case 'Q':
            running = false;
            break;

        case ' ':
            paused = !paused;
            break;

        case 'r':
        case 'R':
            reset_game();
            paused = false;
            break;
    }
}

// Update physics
void update_game(float dt)
{
    for (int i = 0; i < BALL_COUNT; i++)
    {
        move_ball(&balls[i], dt);

        check_wall_collision(
            &balls[i],
            ARENA_WIDTH,
            ARENA_HEIGHT
        );
    }

    // Check every pair of balls
    for (int i = 0; i < BALL_COUNT; i++)
    {
        for (int j = i + 1; j < BALL_COUNT; j++)
        {
            if (resolve_ball_collision(
                &balls[i],
                &balls[j]
            ))
            {
                collision_count++;
            }
        }
    }

    // Correct wall boundaries after ball collisions
    for (int i = 0; i < BALL_COUNT; i++)
    {
        check_wall_collision(
            &balls[i],
            ARENA_WIDTH,
            ARENA_HEIGHT
        );
    }
}

int main(void)
{
    reset_game();

    init_renderer();

    const float dt = 1.0f / 60.0f;

    while (running)
    {
        handle_input();

        if (!running)
            break;

        if (!paused)
            update_game(dt);

        render_game(
            balls,
            BALL_COUNT,
            collision_count,
            paused
        );

        Sleep(16);
    }

    close_renderer();

    return 0;
}

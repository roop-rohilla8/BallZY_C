//Including user-defined and pre created header files
#include "physics.h"
#include <math.h>
#include <stdbool.h>

//function declaration
void move_ball(Ball *ball, float dt)
{
    ball->x += ball->vx * dt;
    ball->y += ball->vy * dt;
}

void check_wall_collision(
    Ball *ball,
    int width,
    int height
)
{
    float min_x = 1.0f + ball->radius;
    float max_x = width - 2.0f - ball->radius;

    float min_y = 1.0f + ball->radius;
    float max_y = height - 4.0f - ball->radius;

    if (ball->x < min_x)
    {
        ball->x = min_x;

        if (ball->vx < 0)
            ball->vx = -ball->vx;
    }

    if (ball->x > max_x)
    {
        ball->x = max_x;

        if (ball->vx > 0)
            ball->vx = -ball->vx;
    }

    if (ball->y < min_y)
    {
        ball->y = min_y;

        if (ball->vy < 0)
            ball->vy = -ball->vy;
    }

    if (ball->y > max_y)
    {
        ball->y = max_y;

        if (ball->vy > 0)
            ball->vy = -ball->vy;
    }
}

bool resolve_ball_collision(Ball *a, Ball *b)
{
    float dx = b->x - a->x;
    float dy = b->y - a->y;

    float distance = sqrtf(dx * dx + dy * dy);

    float min_distance = a->radius + b->radius;

    if (distance >= min_distance)
        return false;

    // Collision normal
    float nx, ny;

    if (distance > 0.0001f)
    {
        nx = dx / distance;
        ny = dy / distance;
    }
    else
    {
        nx = 1.0f;
        ny = 0.0f;
    }

    // Separate overlapping balls
    float overlap = min_distance - distance;

    a->x -= nx * overlap * 0.5f;
    a->y -= ny * overlap * 0.5f;

    b->x += nx * overlap * 0.5f;
    b->y += ny * overlap * 0.5f;

    // Relative velocity
    float relative_vx = b->vx - a->vx;
    float relative_vy = b->vy - a->vy;

    // Velocity along collision normal
    float velocity_normal =
        relative_vx * nx + relative_vy * ny;

    // Ignore separating balls
    if (velocity_normal >= 0)
        return false;

    // Elastic collision: equal masses
    float impulse = -velocity_normal;

    a->vx -= impulse * nx;
    a->vy -= impulse * ny;

    b->vx += impulse * nx;
    b->vy += impulse * ny;

    return true;
}

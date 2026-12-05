#ifndef PHYSICS_H
#define PHYSICS_H

#include "ball.h"
#include <stdbool.h>

void move_ball(Ball *ball, float dt);

void check_wall_collision(
    Ball *ball,
    int width,
    int height
);

bool resolve_ball_collision(
    Ball *a,
    Ball *b
);

#endif
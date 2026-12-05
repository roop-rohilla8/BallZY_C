
#ifndef RENDERER_H
#define RENDERER_H

#include "ball.h"
#include <stdbool.h>

#define SCREEN_WIDTH 76
#define SCREEN_HEIGHT 26

void init_renderer(void);

void render_game(
    Ball balls[],
    int count,
    int collisions,
    bool paused
);

void close_renderer(void);

#endif

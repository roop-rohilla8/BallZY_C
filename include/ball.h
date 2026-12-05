#ifndef BALL_H
#define BALL_H

typedef struct {
    float x;
    float y;

    float vx;
    float vy;

    float radius;
} Ball;

void init_ball(
    Ball *ball,
    float x,
    float y,
    float vx,
    float vy,
    float radius
);

#endif
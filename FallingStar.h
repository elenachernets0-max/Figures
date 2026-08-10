#pragma once

#include "Star.h"

struct FallingStar
{
    Star star;

    int centerY;
    int outerRadius;
    int speed;

    FallingStar(
        int x,
        int y,
        int outerRadius,
        int innerRadius,
        int rayCount,
        int speed)
        : star(x, y, outerRadius, innerRadius, rayCount),
        centerY(y),
        outerRadius(outerRadius),
        speed(speed)
    {
    }

    void move()
    {
        centerY += speed;
        star.move(0, speed);
    }

    bool isBelowWindow(int windowHeight) const
    {
        return centerY - outerRadius > windowHeight;
    }
};

#pragma once

#include "PolygonShape.h"

class Star : public PolygonShape
{
public:
    Star(
        int centerX,
        int centerY,
        int outerRadius,
        int innerRadius,
        int rayCount
    );

private:
    static std::vector<POINT> createPoints(
        int centerX,
        int centerY,
        int outerRadius,
        int innerRadius,
        int rayCount
    );
};
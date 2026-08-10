#include "Star.h"

#include <cmath>
#include <stdexcept>

Star::Star(
    int centerX,
    int centerY,
    int outerRadius,
    int innerRadius,
    int rayCount)
    : PolygonShape(createPoints(
            centerX,
            centerY,
            outerRadius,
            innerRadius,
            rayCount))
{
}

std::vector<POINT> Star::createPoints(
    int centerX,
    int centerY,
    int outerRadius,
    int innerRadius,
    int rayCount)
{
    if (rayCount < 5)
        throw std::invalid_argument("Star must have at least 5 rays");

    std::vector<POINT> points;

    const int pointCount = rayCount * 2;
    const double pi = 3.14159265358979323846;
    const double angleStep = pi / rayCount;

    for (int i = 0; i < pointCount; ++i)
    {
        double radius;

        if (i % 2 == 0)
            radius = outerRadius;
        else
            radius = innerRadius;

        double angle = -pi / 2 + i * angleStep;

        POINT point;
        point.x = static_cast<LONG>(centerX + radius * std::cos(angle));
        point.y = static_cast<LONG>(centerY + radius * std::sin(angle));

        points.push_back(point);
    }

    return points;
}
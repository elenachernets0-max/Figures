#include "DefaultScene.h"

#include "Square.h"
#include "Triangle.h"
#include "Circle.h"
#include "Rect.h"

#include <cmath>
#include <memory>
#include <utility>

namespace
{
    constexpr COLORREF SQUARE_COLOR = RGB(200, 220, 255);
    constexpr COLORREF TRIANGLE_COLOR = RGB(200, 255, 210);
    constexpr COLORREF CIRCLE_COLOR = RGB(255, 240, 170);
    constexpr COLORREF RECTANGLE_COLOR = RGB(255, 180, 180);

    constexpr int SQUARE_SIZE = 420;
    constexpr double RECTANGLE_ASPECT_RATIO = 3.0 / 2.0;

    double distance(const POINT& p1, const POINT& p2)
    {
        double dx = static_cast<double>(p2.x - p1.x);
        double dy = static_cast<double>(p2.y - p1.y);

        return std::sqrt(dx * dx + dy * dy);
    }

    void calculateIncircle(const POINT& a, const POINT& b, const POINT& c,
        double& centerX, double& centerY, double& radius)
    {
        double sideA = distance(b, c);
        double sideB = distance(a, c);
        double sideC = distance(a, b);

        double perimeter = sideA + sideB + sideC;

        centerX = (sideA * a.x + sideB * b.x + sideC * c.x) / perimeter;
        centerY = (sideA * a.y + sideB * b.y + sideC * c.y) / perimeter;

        double area = std::abs(
            a.x * (b.y - c.y) +
            b.x * (c.y - a.y) +
            c.x * (a.y - b.y)
        ) / 2.0;

        double semiperimeter = perimeter / 2.0;

        radius = area / semiperimeter;
    }
}

void DefaultScene::rebuild(const RECT& clientRect)
{
    m_shapes.clear();

    m_width = clientRect.right - clientRect.left;
    m_height = clientRect.bottom - clientRect.top;

    const int sceneCenterX = m_width / 2;
    const int sceneCenterY = m_height / 2;

    const int squareLeft = sceneCenterX - SQUARE_SIZE / 2;
    const int squareTop = sceneCenterY - SQUARE_SIZE / 2;
    const int squareRight = sceneCenterX + SQUARE_SIZE / 2;
    const int squareBottom = sceneCenterY + SQUARE_SIZE / 2;


    auto square = std::make_unique<Square>(squareLeft, squareTop, SQUARE_SIZE);
    square->setFillColor(SQUARE_COLOR);
    m_shapes.push_back(std::move(square));


    POINT top = { sceneCenterX, squareTop };
    POINT left = { squareLeft, squareBottom };
    POINT right = { squareRight, squareBottom };

    auto triangle = std::make_unique<Triangle>(top, left, right);
    triangle->setFillColor(TRIANGLE_COLOR);
    m_shapes.push_back(std::move(triangle));


    double circleCenterX = 0.0;
    double circleCenterY = 0.0;
    double circleRadius = 0.0;

    calculateIncircle(top, left, right, circleCenterX, circleCenterY, circleRadius);

    int circleX = static_cast<int>(std::round(circleCenterX));
    int circleY = static_cast<int>(std::round(circleCenterY));
    int radius = static_cast<int>(std::round(circleRadius));

    auto circle = std::make_unique<Circle>(circleX, circleY, radius);
    circle->setFillColor(CIRCLE_COLOR);
    m_shapes.push_back(std::move(circle));


    double rectangleHeight = (2.0 * radius) /
        std::sqrt(RECTANGLE_ASPECT_RATIO * RECTANGLE_ASPECT_RATIO + 1.0);

    double rectangleWidth = RECTANGLE_ASPECT_RATIO * rectangleHeight;

    int rectangleWidthInt = static_cast<int>(std::round(rectangleWidth));
    int rectangleHeightInt = static_cast<int>(std::round(rectangleHeight));

    auto rectangle = std::make_unique<Rect>(
        circleX - rectangleWidthInt / 2,
        circleY - rectangleHeightInt / 2,
        rectangleWidthInt,
        rectangleHeightInt
    );

    rectangle->setFillColor(RECTANGLE_COLOR);
    m_shapes.push_back(std::move(rectangle));
}

void DefaultScene::paint(HDC hdc, const RECT& clientRect)
{
    int width = clientRect.right - clientRect.left;
    int height = clientRect.bottom - clientRect.top;

    if (m_shapes.empty() || width != m_width || height != m_height)
        rebuild(clientRect);

    for (const auto& shape : m_shapes)
        shape->paint(hdc);
}
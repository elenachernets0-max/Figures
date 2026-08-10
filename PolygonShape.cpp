#include "PolygonShape.h"

PolygonShape::PolygonShape(std::initializer_list<POINT> points) : Shape(),
    m_points(points)
{
}

PolygonShape::PolygonShape(std::vector<POINT> points)
    : m_points(std::move(points))
{
}

void PolygonShape::paintShape(HDC hdc) const
{
    Polygon(hdc, m_points.data(), static_cast<int>(m_points.size())); 
}

void PolygonShape::move(int dx, int dy)
{
    for (POINT& point : m_points) {
        point.x += dx;
        point.y += dy;
    }
}
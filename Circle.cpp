#include "Circle.h"

Circle::Circle(int x, int y, int radius) : Shape(),
     m_centerX(x),
     m_centerY(y),
     m_radius(radius)
{}

void Circle::paintShape(HDC hdc) const
{
    Ellipse(hdc, m_centerX - m_radius, 
                 m_centerY + m_radius, 
                 m_centerX + m_radius, 
                 m_centerY - m_radius);
}

void Circle::move(int dx, int dy)
{
    m_centerX += dx;
    m_centerY += dy;
}
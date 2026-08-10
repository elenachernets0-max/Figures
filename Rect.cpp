#include "Rect.h"

Rect::Rect(int x, int y, int width, int height) : Shape(),
    m_x(x), 
    m_y(y), 
    m_width(width), 
    m_height(height)
{
}

void Rect::paintShape(HDC hdc) const
{
    Rectangle(hdc, m_x, m_y, m_x + m_width, m_y + m_height);
}

void Rect::move(int dx, int dy)
{
    m_x += dx;
    m_y += dy;
}
    


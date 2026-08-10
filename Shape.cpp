#include "Shape.h"
#include "GdiObject.h"

Shape::Shape()
    : m_fillColor(RGB(255, 255, 255)),
    m_lineColor(RGB(0, 0, 0))
{
}

void Shape::setFillColor(COLORREF color)
{
    m_fillColor = color;
}

void Shape::setLineColor(COLORREF color)
{
    m_lineColor = color;
}

void Shape::paint(HDC hdc) const
{
    UniqueGdiObject<HBRUSH> brush(CreateSolidBrush(m_fillColor));
    UniqueGdiObject<HPEN> pen(CreatePen(PS_SOLID, 1, m_lineColor));

    if (!brush || !pen)
        return;

    ScopedSelectObject selectedBrush(hdc, brush.get());
    ScopedSelectObject selectedPen(hdc, pen.get());

    paintShape(hdc);
}
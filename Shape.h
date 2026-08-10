#pragma once

#include <Windows.h>

class Shape
{
public:
    Shape();

    virtual ~Shape() = default;

    void paint(HDC hdc) const;

    virtual void move(int dx, int dy) = 0;

    void setFillColor(COLORREF color);
    void setLineColor(COLORREF color);

protected:
    virtual void paintShape(HDC hdc) const = 0;

    COLORREF m_fillColor;
    COLORREF m_lineColor;
};


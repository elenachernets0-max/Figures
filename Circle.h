#pragma once
#include "Shape.h"

class Circle : public Shape
{
public:
	Circle(int centerX, int centerY, int radius);

	void move(int dx, int dy) override;

protected:
	void paintShape(HDC hdc) const override;

private:
	int m_centerX;
	int m_centerY;
	int m_radius;
};


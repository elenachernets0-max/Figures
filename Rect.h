#pragma once
#include "Shape.h"

class Rect : public Shape
{

public:
	Rect(int x, int y, int width, int height);

	void move(int dx, int dy) override;

protected:
	void paintShape(HDC hdc) const override;

private:
	int m_x;
	int m_y;
	int m_width;
	int m_height;
};


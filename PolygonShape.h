#pragma once
#include "Shape.h"

#include <vector>
#include <initializer_list>

class PolygonShape : public Shape
{
public:
	PolygonShape(std::initializer_list<POINT> points);
	PolygonShape(std::vector<POINT> points);

	void move(int dx, int dy) override;

protected:
	void paintShape(HDC hdc) const override;

private:
	std::vector<POINT> m_points;
};


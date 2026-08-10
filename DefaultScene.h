#pragma once

#include <Windows.h>
#include <memory>
#include <vector>

#include "Shape.h"

class DefaultScene
{
public:
    void paint(HDC hdc, const RECT& clientRect);

private:
    void rebuild(const RECT& clientRect);

    std::vector<std::unique_ptr<Shape>> m_shapes;

    int m_width = 0;
    int m_height = 0;
};
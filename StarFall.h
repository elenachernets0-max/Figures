#pragma once

#include "FallingStar.h"

#include <Windows.h>
#include <vector>

class Starfall
{
public:
    static constexpr int BUTTON_ID = 1001;

    Starfall() = default;

    Starfall(const Starfall&) = delete;
    Starfall& operator=(const Starfall&) = delete;

    void createButton(HWND parentWindow, HINSTANCE instance);
    void start(HWND hWnd);
    bool handleTimer(HWND hWnd, WPARAM timerId);
    void paint(HDC hdc, const RECT& clientRect) const;
    void stop(HWND hWnd);

    bool isActive() const;

private:
    enum class State
    {
        Idle,
        Darkening,
        Falling,
        Lightening
    };

    static constexpr int DARK_BACKGROUND = 25;
    static constexpr UINT_PTR TIMER_ID = 1;
    static constexpr UINT TIMER_INTERVAL = 16;

    State m_state = State::Idle;
    std::vector<FallingStar> m_stars;
    int m_backgroundLevel = 255;
    HWND m_button = nullptr;

    static int randomInt(int min, int max);
    void generateStars(HWND hWnd);
};


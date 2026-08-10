#include "Starfall.h"
#include "GdiObject.h"

#include <algorithm>
#include <random>

int Starfall::randomInt(int min, int max)
{
    static std::mt19937 generator(std::random_device{}());
    std::uniform_int_distribution<int> distribution(min, max);
    return distribution(generator);
}

void Starfall::createButton(HWND parentWindow, HINSTANCE instance)
{
    m_button = CreateWindow(
        L"BUTTON",
        L"Звездопад",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        20, 20, 120, 30,
        parentWindow,
        reinterpret_cast<HMENU>(BUTTON_ID),
        instance,
        nullptr
    );
}

void Starfall::generateStars(HWND hWnd)
{
    RECT rect;
    GetClientRect(hWnd, &rect);

    const int windowWidth = rect.right - rect.left;
    const int windowHeight = rect.bottom - rect.top;

    m_stars.clear();

    if (windowWidth <= 80 || windowHeight <= 0)
        return;

    constexpr int STAR_COUNT = 30;

    for (int i = 0; i < STAR_COUNT; ++i)
    {
        int outerRadius = randomInt(10, 40);
        int innerRadius = outerRadius / 2;
        int rayCount = randomInt(5, 9);
        int speed = randomInt(1, 3);

        int x = randomInt(outerRadius, windowWidth - outerRadius);
        int y = -outerRadius - randomInt(0, windowHeight);

        m_stars.emplace_back(x, y, outerRadius, innerRadius, rayCount, speed);

        COLORREF color = RGB(randomInt(150, 255), randomInt(150, 255), randomInt(150, 255));
        m_stars.back().star.setFillColor(color);
        m_stars.back().star.setLineColor(color);
    }
}

void Starfall::start(HWND hWnd)
{
    if (m_state != State::Idle)
        return;

    if (m_button != nullptr)
        ShowWindow(m_button, SW_HIDE);

    m_state = State::Darkening;
    SetTimer(hWnd, TIMER_ID, TIMER_INTERVAL, nullptr);
}

bool Starfall::handleTimer(HWND hWnd, WPARAM timerId)
{
    if (timerId != TIMER_ID)
        return false;

    if (m_state == State::Darkening)
    {
        m_backgroundLevel -= 3;

        if (m_backgroundLevel <= DARK_BACKGROUND)
        {
            m_backgroundLevel = DARK_BACKGROUND;
            generateStars(hWnd);
            m_state = State::Falling;
        }
    }
    else if (m_state == State::Falling)
    {
        RECT rect;
        GetClientRect(hWnd, &rect);

        for (FallingStar& star : m_stars)
            star.move();

        m_stars.erase(
            std::remove_if(m_stars.begin(), m_stars.end(),
                [rect](const FallingStar& star)
                {
                    return star.isBelowWindow(rect.bottom);
                }),
            m_stars.end()
        );

        if (m_stars.empty())
            m_state = State::Lightening;
    }
    else if (m_state == State::Lightening)
    {
        m_backgroundLevel += 3;

        if (m_backgroundLevel >= 255)
        {
            m_backgroundLevel = 255;
            m_state = State::Idle;

            KillTimer(hWnd, TIMER_ID);

            if (m_button != nullptr)
                ShowWindow(m_button, SW_SHOW);
        }
    }

    InvalidateRect(hWnd, nullptr, FALSE);
    UpdateWindow(hWnd);

    return true;
}

void Starfall::paint(HDC hdc, const RECT& clientRect) const
{
    UniqueGdiObject<HBRUSH> backgroundBrush(
        CreateSolidBrush(RGB(m_backgroundLevel, m_backgroundLevel, m_backgroundLevel))
    );

    if (!backgroundBrush)
        return;

    FillRect(hdc, &clientRect, backgroundBrush.get());

    for (const FallingStar& fallingStar : m_stars)
        fallingStar.star.paint(hdc);
}

void Starfall::stop(HWND hWnd)
{
    KillTimer(hWnd, TIMER_ID);

    m_stars.clear();
    m_backgroundLevel = 255;
    m_state = State::Idle;

    if (m_button != nullptr)
        ShowWindow(m_button, SW_SHOW);
}

bool Starfall::isActive() const
{
    return m_state != State::Idle;
}
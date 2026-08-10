#pragma once

#include <Windows.h>
#include <utility>

template <typename T>
class UniqueGdiObject
{
public:
    explicit UniqueGdiObject(T object = nullptr) noexcept : m_object(object)
    {
    }

    ~UniqueGdiObject()
    {
        reset();
    }

    UniqueGdiObject(const UniqueGdiObject&) = delete;
    UniqueGdiObject& operator=(const UniqueGdiObject&) = delete;

    UniqueGdiObject(UniqueGdiObject&& other) noexcept : m_object(other.m_object)
    {
        other.m_object = nullptr;
    }

    UniqueGdiObject& operator=(UniqueGdiObject&& other) noexcept
    {
        if (this != &other)
        {
            reset();
            m_object = other.m_object;
            other.m_object = nullptr;
        }

        return *this;
    }

    T get() const noexcept
    {
        return m_object;
    }

    explicit operator bool() const noexcept
    {
        return m_object != nullptr;
    }

    void reset(T object = nullptr) noexcept
    {
        if (m_object != nullptr)
            DeleteObject(m_object);

        m_object = object;
    }

private:
    T m_object = nullptr;
};


class UniqueMemoryDC
{
public:
    explicit UniqueMemoryDC(HDC referenceDC) noexcept : m_hdc(CreateCompatibleDC(referenceDC))
    {
    }

    ~UniqueMemoryDC()
    {
        if (m_hdc != nullptr)
            DeleteDC(m_hdc);
    }

    UniqueMemoryDC(const UniqueMemoryDC&) = delete;
    UniqueMemoryDC& operator=(const UniqueMemoryDC&) = delete;

    UniqueMemoryDC(UniqueMemoryDC&& other) noexcept : m_hdc(other.m_hdc)
    {
        other.m_hdc = nullptr;
    }

    UniqueMemoryDC& operator=(UniqueMemoryDC&& other) noexcept
    {
        if (this != &other)
        {
            if (m_hdc != nullptr)
                DeleteDC(m_hdc);

            m_hdc = other.m_hdc;
            other.m_hdc = nullptr;
        }

        return *this;
    }

    HDC get() const noexcept
    {
        return m_hdc;
    }

    explicit operator bool() const noexcept
    {
        return m_hdc != nullptr;
    }

private:
    HDC m_hdc = nullptr;
};


class ScopedSelectObject
{
public:
    ScopedSelectObject(HDC hdc, HGDIOBJ object) : m_hdc(hdc), m_oldObject(SelectObject(hdc, object))
    {
    }

    ~ScopedSelectObject()
    {
        if (m_oldObject != nullptr && m_oldObject != HGDI_ERROR)
            SelectObject(m_hdc, m_oldObject);
    }

    ScopedSelectObject(const ScopedSelectObject&) = delete;
    ScopedSelectObject& operator=(const ScopedSelectObject&) = delete;

private:
    HDC m_hdc = nullptr;
    HGDIOBJ m_oldObject = nullptr;
};
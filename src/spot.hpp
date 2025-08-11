#pragma once

#include <cstdarg>

namespace Raylib
{
#include <raylib.h>
};

#include <vector>

class Spot
{
public:

    Spot(Raylib::Vector2 pos = { 0, 0 }) noexcept;

    inline Raylib::Vector2 pos() const noexcept { return m_pos; }

    inline void setF(int f) noexcept { m_f = f; }
    inline int F() const noexcept { return m_f; }

    inline void setG(int g) noexcept { m_g = g; }
    inline int G() const noexcept { return m_g; }

    inline void setH(int h) noexcept { m_h = h; }
    inline int H() const noexcept { return m_h; }

    inline void setHeight(int height) noexcept { m_height = height; }
    inline int height() const noexcept { return m_height; }

    inline void setWidth(int width) noexcept { m_width = width; }
    inline int width() const noexcept { return m_width; }

    inline void setPrevious(Spot *previous) noexcept { m_previous = previous; }
    inline Spot *previous() const noexcept { return m_previous; }

    void addNeighbour(Spot *spot) noexcept;
    inline const std::vector<Spot *> &neighbours() const noexcept
    {
        return m_neighbours;
    }

    void show(int scalew, int scaleh, Raylib::Color color) noexcept;

    inline void setWall(bool state) noexcept { m_wall = state; }
    inline bool isWall() const noexcept { return m_wall; }

    bool operator==(const Spot &other) const noexcept
    {
        return m_pos.x == other.m_pos.x && m_pos.y == other.m_pos.y;
    }

private:

    Spot *m_previous{ nullptr };
    Raylib::Vector2 m_pos{ 0, 0 };
    int m_f{ 0 }, m_g{ 0 }, m_h{ 0 };
    int m_width{ 0 }, m_height{ 0 };
    std::vector<Spot *> m_neighbours;
    bool m_wall{ false };
};

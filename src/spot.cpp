#include "spot.hpp"

#include <raylib.h>

Spot::Spot(Raylib::Vector2 pos) noexcept : m_pos(pos) {}

void
Spot::addNeighbour(Spot *spot) noexcept
{
    m_neighbours.push_back(spot);
}

void
Spot::show(int scalew, int scaleh, Raylib::Color color) noexcept
{
    // DrawRectangle(m_pos.x * scalew, m_pos.y * scaleh, scalew - 1, scaleh - 1,
    // color);
    Raylib::DrawEllipse(m_pos.x * scalew + scalew / 2,
                        m_pos.y * scaleh + scaleh / 2, 5, 5, color);
}

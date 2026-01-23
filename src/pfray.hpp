#pragma once

#include "argparse.hpp"
#include "spot.hpp"

#include <algorithm>
#include <random>
#include <vector>

namespace Raylib
{
#include <raylib.h>
} // namespace Raylib

class Pfray
{
public:

    Pfray(const argparse::ArgumentParser &args) noexcept;
    ~Pfray() noexcept;
    void loop() noexcept;

private:

    void reset() noexcept;
    void parse_args(const argparse::ArgumentParser &args) noexcept;
    float heuristic(Spot *a, Spot *b) noexcept;
    void genMaze() noexcept;
    void render() noexcept;
    void renderGrid() noexcept;
    void handleKeybind() noexcept;

    template <typename T>
    inline void removeFromVec(std::vector<T> &vec, const T &elem) noexcept
    {
        vec.erase(std::remove(vec.begin(), vec.end(), elem), vec.end());
    }

    template <typename T>
    inline bool vecIsMember(std::vector<T> &vec, const T &elem) const noexcept
    {
        return std::find(vec.cbegin(), vec.cend(), elem) != vec.cend();
    }

    void A_star() noexcept;

    int m_rows{ 50 }, m_cols{ 50 }, m_fps{ 60 };
    std::vector<Spot *> m_closeSet;
    std::vector<Spot *> m_openSet;
    std::vector<std::vector<Spot *>> m_grid;
    Raylib::Vector2 m_start_vec{ 0, 0 }, m_end_vec{ 49, 49 };
    Spot *m_start{ nullptr }, *m_end{ nullptr };
    int m_width, m_height;
    float m_width_scale{ 1.0f }, m_height_scale{ 1.0f };
    bool m_no_solution{ false }, m_solution_found{ false },
        m_diagonals_allowed{ true };
    Spot *m_current{ nullptr };
    std::mt19937 m_randgen;
    std::uniform_real_distribution<float> m_randdist;
};

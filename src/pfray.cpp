#include "pfray.hpp"

#include "argparse.hpp"

// dd
#include <cmath>
#include <print>
#include <raylib.h>

Pfray::Pfray(const argparse::ArgumentParser &args) noexcept
{
    std::random_device rd;
    m_randgen = std::mt19937(rd());

    // Distribution: integer from 1 to 10
    m_randdist = std::uniform_real_distribution<float>(0.0f, 1.0f);

    parse_args(args);

    Raylib::InitWindow(800, 600, "pfray");
}

Pfray::~Pfray() noexcept
{
    Raylib::CloseWindow();
    for (auto &row : m_grid)
        for (Spot *s : row)
            delete s;
}

// Runs the main raylib loop
void
Pfray::loop() noexcept
{
    using namespace Raylib;
    m_grid.resize(m_rows); // resize outer vector to m_rows
    for (int i = 0; i < m_rows; i++)
        m_grid[i].resize(m_cols); // resize each inner vector to m_cols

    genMaze();

    // Add neighbours
    for (int i = 0; i < m_rows; i++)
    {
        for (int j = 0; j < m_cols; j++)
        {
            Spot *s = m_grid[i][j];

            if (i < m_cols - 1) s->addNeighbour(m_grid.at(i + 1).at(j));
            if (i > 0) s->addNeighbour(m_grid.at(i - 1).at(j));
            if (j < m_rows - 1) s->addNeighbour(m_grid.at(i).at(j + 1));
            if (j > 0) s->addNeighbour(m_grid.at(i).at(j - 1));

            if (m_diagonals_allowed)
            {
                if (i > 0 && j > 0) s->addNeighbour(m_grid.at(i - 1).at(j - 1));
                if (i > 0 && j < m_rows - 1)
                    s->addNeighbour(m_grid.at(i - 1).at(j + 1));
                if (i < m_cols - 1 && j < m_rows - 1)
                {
                    s->addNeighbour(m_grid.at(i + 1).at(j + 1));
                }
            }
        }
    }

    SetTargetFPS(m_fps);

    m_width  = 800;
    m_height = 600;

    m_start = m_grid[m_start_vec.x][m_start_vec.y];
    m_end   = m_grid[m_end_vec.x - 1][m_end_vec.y - 1];

    m_start->setWall(false);
    m_end->setWall(false);

    m_width_scale  = m_width / static_cast<float>(m_cols);
    m_height_scale = m_height / static_cast<float>(m_cols);

    m_openSet.push_back(m_start);

    while (!WindowShouldClose())
    {
        if (!m_solution_found && !m_no_solution) A_star();
        handleKeybind();
        render();
    }
}

// Render stuff here
void
Pfray::render() noexcept
{
    using namespace Raylib;

    BeginDrawing();
    ClearBackground(BLACK);
    renderGrid();

    // for (Spot *s : m_openSet)
    // {
    //     s->show(m_width_scale, m_height_scale);
    // }

    // for (Spot *s : m_closeSet)
    // {
    //     s->show(m_width_scale, m_height_scale);
    // }

    std::vector<Spot *> path;
    Spot *temp;
    if (m_solution_found) { temp = m_end; }
    else { temp = m_current; }

    while (temp)
    {
        path.push_back(temp);
        temp = temp->previous();
    }

    for (Spot *s : path)
    {
        s->show(m_width_scale, m_height_scale, BLUE);
    }

    if (m_no_solution)
    {
        DrawText("No solution", 30, 30, 30, RED);
        // std::print("No solution!");
    }

    EndDrawing();
}

// The A* algorithm for path finding
void
Pfray::A_star() noexcept
{
    if (m_solution_found) return;

    if (!m_openSet.empty())
    {
        int lowestIndex = 0;
        for (int i = 0; i < m_openSet.size(); i++)
        {
            if (m_openSet.at(i)->F() < m_openSet.at(lowestIndex)->F())
            {
                lowestIndex = i;
            }
        }

        m_current = m_openSet.at(lowestIndex);

        // Solution found
        if (m_current == m_end)
        {
            m_solution_found = true;

            return;
        }

        removeFromVec(m_openSet, m_current);
        m_closeSet.push_back(m_current);

        std::vector<Spot *> neighbours = m_current->neighbours();

        for (Spot *neighbour : neighbours)
        {
            if (!neighbour->isWall() && !vecIsMember(m_closeSet, neighbour))
            {
                int g = m_current->G() + 1;

                if (vecIsMember(m_openSet, neighbour))
                {
                    if (g < neighbour->G())
                    {
                        neighbour->setG(g);
                        neighbour->setPrevious(m_current);
                    }
                }
                else
                {
                    neighbour->setG(g);
                    neighbour->setPrevious(m_current);
                    m_openSet.push_back(neighbour);
                }
            }

            neighbour->setH(heuristic(neighbour, m_end));
            neighbour->setF(neighbour->G() + neighbour->H());
        }
    }
    else { m_no_solution = true; }
}

// Function that generates the maze
void
Pfray::genMaze() noexcept
{
    using namespace Raylib;

    for (int i = 0; i < m_rows; i++)
    {
        for (int j = 0; j < m_cols; j++)
        {
            Spot *s = new Spot(Vector2{ i, j });

            if (m_randdist(m_randgen) < 0.5) { s->setWall(true); }
            s->setWidth(m_width_scale - 1);
            s->setHeight(m_height_scale - 1);
            m_grid[i][j] = s;
        }
    }
}

// The heuristics function required for A*
float
Pfray::heuristic(Spot *a, Spot *b) noexcept
{
    const Raylib::Vector2 &posa = a->pos();
    const Raylib::Vector2 &posb = b->pos();

    // return std::sqrt(std::pow(posa.x - posb.x, 2) +
    //                  std::pow(posa.y - posb.y, 2));

    return std::abs(posa.x - posb.x) + std::abs(posa.y - posb.y);
}

void
Pfray::renderGrid() noexcept
{
    for (int i = 0; i < m_rows; i++)
    {
        for (int j = 0; j < m_cols; j++)
        {
            Spot *s = m_grid.at(i).at(j);
            if (s->isWall())
                s->show(m_width_scale, m_height_scale, Raylib::BLACK);
            else
                s->show(m_width_scale, m_height_scale, Raylib::RAYWHITE);
        }
    }
}

void
Pfray::parse_args(const argparse::ArgumentParser &args) noexcept
{
    if (args.is_used("--cols")) m_cols = stoi(args.get<std::string>("--cols"));

    if (args.is_used("--rows")) m_rows = stoi(args.get<std::string>("--rows"));

    if (args.is_used("--no-diag")) { m_diagonals_allowed = false; }

    if (args.is_used("--start"))
    {
        std::vector<double> vec = args.get<std::vector<double>>("--start");
        if (vec.size() == 2)
        {
            m_start_vec = Raylib::Vector2(vec.at(0), vec.at(1));
        }
    }

    if (args.is_used("--end"))
    {
        std::vector<double> vec = args.get<std::vector<double>>("--end");
        if (vec.size() == 2)
        {
            m_end_vec = Raylib::Vector2(vec.at(0), vec.at(1));
        }
    }
}

void
Pfray::handleKeybind() noexcept
{
    using namespace Raylib;

    if (IsKeyPressed(KEY_R)) { reset(); }
}

void
Pfray::reset() noexcept
{
    // 1. Delete old grid
    for (auto &row : m_grid)
        for (Spot *s : row)
            delete s;
    m_grid.clear();

    // 2. Reset pathfinding state
    m_openSet.clear();
    m_closeSet.clear();
    m_current        = nullptr;
    m_solution_found = false;
    m_no_solution    = false;

    // 3. Rebuild grid
    m_grid.resize(m_rows);
    for (int i = 0; i < m_rows; i++)
        m_grid[i].resize(m_cols);

    genMaze();

    // 4. Re-add neighbours
    for (int i = 0; i < m_rows; i++)
    {
        for (int j = 0; j < m_cols; j++)
        {
            Spot *s = m_grid[i][j];

            if (i < m_cols - 1) s->addNeighbour(m_grid.at(i + 1).at(j));
            if (i > 0) s->addNeighbour(m_grid.at(i - 1).at(j));
            if (j < m_rows - 1) s->addNeighbour(m_grid.at(i).at(j + 1));
            if (j > 0) s->addNeighbour(m_grid.at(i).at(j - 1));

            if (m_diagonals_allowed)
            {
                if (i > 0 && j > 0) s->addNeighbour(m_grid.at(i - 1).at(j - 1));
                if (i > 0 && j < m_rows - 1)
                    s->addNeighbour(m_grid.at(i - 1).at(j + 1));
                if (i < m_cols - 1 && j < m_rows - 1)
                    s->addNeighbour(m_grid.at(i + 1).at(j + 1));
            }
        }
    }

    // 5. Reset start and end
    m_start = m_grid[m_start_vec.x][m_start_vec.y];
    m_end   = m_grid[m_end_vec.x - 1][m_end_vec.y - 1];
    m_start->setWall(false);
    m_end->setWall(false);

    m_width_scale  = m_width / static_cast<float>(m_cols);
    m_height_scale = m_height / static_cast<float>(m_cols);

    // 6. Add start to open set
    m_openSet.push_back(m_start);
}

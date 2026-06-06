#include "block.hpp"
#include "board.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <print>
#include <raylib.h>
#include <vector>

void Block::Update(float dt)
{
    if (m_PosY + m_Height < g_Board.c_NumRows)
    {
        m_FallTimer.Step(dt);

        if (m_FallTimer.isDone())
        {
            m_PosY++;
            m_FallTimer.Reset();
        }
    }
    else
    {
        g_Board.Set(m_CurrShape, m_PosX, m_PosY, m_Type);
        m_ShouldMove = false;
        g_Board.Print();
    }
    Move();
}

void Block::Move()
{

    const int maxX = g_Board.c_NumCols - m_Width;
    // const int maxY = g_Board.c_NumRows - m_Height;
    if (IsKeyPressed(KEY_RIGHT))
        m_PosX = std::clamp(m_PosX + 1, 0, maxX);
    else if (IsKeyPressed(KEY_LEFT))
        m_PosX = std::clamp(m_PosX - 1, 0, maxX);
    else if (IsKeyPressed(KEY_DOWN))
        Rotate();
}

void Block::Draw()
{
    for (size_t sj = 0; sj < m_CurrShape.size(); sj++)
    {
        for (size_t si = 0; si < m_CurrShape[sj].size(); si++)
        {
            if (m_CurrShape[sj][si] == 0)
                continue;

            const int i = m_PosX + si;
            const int j = m_PosY + sj;
            DrawRectangle(i * g_Board.c_CellSize, j * g_Board.c_CellSize, g_Board.c_CellSize, g_Board.c_CellSize, RED);
            DrawBlock(i, j, RED);
        }
    }
}

void Block::Rotate()
{
    std::vector<std::vector<int>> result(m_CurrShape.at(0).size(), std::vector<int>(m_CurrShape.size()));

    for (size_t i = 0; i < m_CurrShape.size(); ++i)
    {
        for (size_t j = 0; j < m_CurrShape.at(i).size(); ++j)
        {
            result.at(j).at(i) = m_CurrShape.at(i).at(j);
        }
    }

    std::println("Width + Pos: {}", m_Width + m_PosX);
    std::println("Num of Rows: {}", g_Board.c_NumCols);
    if (m_Width + m_PosX > g_Board.c_NumCols)
    {
        int diff = (m_Width + m_PosX) - g_Board.c_NumCols;
        std::println("diff: {}", diff);
        m_PosX -= diff;
    }
    m_CurrShape = result;

    m_Width = m_CurrShape.size();
    m_Height = m_CurrShape.at(0).size();
}

void DrawBlock(int x, int y, Color fg, Color border)
{
    float posX = x * g_Board.c_CellSize;
    float posY = y * g_Board.c_CellSize;
    float size = g_Board.c_CellSize;
    DrawRectangleGradientV(posX, posY, size, size, fg, WHITE);
    DrawRectangleLinesEx({.x = posX, .y = posY, .width = size, .height = size}, 2, border);
}

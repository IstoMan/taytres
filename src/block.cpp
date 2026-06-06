#include "block.hpp"
#include <algorithm>
#include <raylib.h>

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
        g_Board.Set(m_Shape, m_PosX, m_PosY, m_Type);
        m_ShouldMove = false;
        g_Board.Print();
    }
    Move();
}

void Block::Move()
{

    const int maxX = g_Board.c_NumCols - m_Width;
    const int maxY = g_Board.c_NumRows - m_Height;
    if (IsKeyPressed(KEY_RIGHT))
        m_PosX = std::clamp(m_PosX + 1, 0, maxX);
    else if (IsKeyPressed(KEY_LEFT))
        m_PosX = std::clamp(m_PosX - 1, 0, maxX);
    else if (IsKeyPressed(KEY_DOWN))
        m_PosY = std::clamp(m_PosY + 1, 0, maxY);
}

void Block::Draw()
{
    for (int sj = 0; sj < static_cast<int>(m_Shape.size()); sj++)
    {
        for (int si = 0; si < static_cast<int>(m_Shape[sj].size()); si++)
        {
            if (m_Shape[sj][si] == 0)
                continue;

            const int i = m_PosX + si;
            const int j = m_PosY + sj;
            DrawRectangle(i * g_Board.c_CellSize, j * g_Board.c_CellSize, g_Board.c_CellSize, g_Board.c_CellSize, RED);
            DrawBlock(i, j, RED);
        }
    }
}

void DrawBlock(int x, int y, Color fg, Color border)
{
    float posX = x * g_Board.c_CellSize;
    float posY = y * g_Board.c_CellSize;
    float size = g_Board.c_CellSize;
    DrawRectangleGradientV(posX, posY, size, size, fg, WHITE);
    DrawRectangleLinesEx({.x = posX, .y = posY, .width = size, .height = size}, 2, border);
}

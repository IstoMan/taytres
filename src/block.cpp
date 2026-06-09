#include "block.hpp"
#include "board.hpp"
#include <algorithm>
#include <raylib.h>
#include <unordered_map>
#include <vector>

std::unordered_map<BlockType, BlockInfo> BlockDesc = {
    {BlockType::I, {.Shape = {{1, 1, 1, 1}}, .Color = SKYBLUE}},
    {BlockType::J, {.Shape = {{1, 0, 0}, {1, 1, 1}}, .Color = BLUE}},
    {BlockType::L, {.Shape = {{0, 0, 1}, {1, 1, 1}}, .Color = ORANGE}},
    {BlockType::O, {.Shape = {{1, 1}, {1, 1}}, .Color = YELLOW}},
    {BlockType::S, {.Shape = {{0, 1, 1}, {1, 1, 0}}, .Color = YELLOW}},
    {BlockType::T, {.Shape = {{0, 1, 0}, {1, 1, 1}}, .Color = PURPLE}},
    {BlockType::Z, {.Shape = {{1, 1, 0}, {0, 1, 1}}, .Color = RED}},
};

Block::Block(BlockType type)
{
    m_Info = BlockDesc[type];
    m_CurrShape = m_Info.Shape;
    m_Width = m_CurrShape[0].size();
    m_Height = m_CurrShape.size();
}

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
    Move(dt);
}

void Block::Move(float dt)
{

    const int maxX = g_Board.c_NumCols - m_Width;
    m_MoveTimer.Step(dt);
    if (m_MoveTimer.isDone())
    {
        if (IsKeyDown(KEY_RIGHT))
            m_PosX = std::clamp(m_PosX + 1, 0, maxX);
        else if (IsKeyDown(KEY_LEFT))
            m_PosX = std::clamp(m_PosX - 1, 0, maxX);
        else if (IsKeyDown(KEY_UP))
            Rotate();

        m_MoveTimer.Reset();
    }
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
            DrawBlock(i, j, m_Info.Color);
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

    m_Width = m_CurrShape.size();
    m_Height = m_CurrShape.at(0).size();

    if (m_Width + m_PosX > g_Board.c_NumCols)
    {
        m_PosX -= (m_Width + m_PosX) - g_Board.c_NumCols;
    }
    m_CurrShape = result;
}

void DrawBlock(int x, int y, Color fg, Color border)
{
    float posX = x * g_Board.c_CellSize;
    float posY = y * g_Board.c_CellSize;
    float size = g_Board.c_CellSize;
    DrawRectangle(posX, posY, size, size, fg);
    DrawRectangleLinesEx({.x = posX, .y = posY, .width = size, .height = size}, 2, border);
}

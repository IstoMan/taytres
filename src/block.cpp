#include "block.hpp"
#include "board.hpp"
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
    m_Type = type;
    m_Info = BlockDesc[type];
    m_CurrShape = m_Info.Shape;
    m_Width = m_CurrShape[0].size();
    m_Height = m_CurrShape.size();
    m_PosX = (g_Board.c_NumCols - m_Width) / 2;
}

bool Block::Move(int dx, int dy)
{
    if (m_Locked)
        return false;

    if (!g_Board.CanPlace(m_CurrShape, m_PosX + dx, m_PosY + dy))
        return false;

    m_PosX += dx;
    m_PosY += dy;
    return true;
}

void Block::HardDrop()
{
    while (Move(0, 1))
    {
    }
    Lock();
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
    if (m_Locked)
        return;

    std::vector<std::vector<int>> result(m_CurrShape.at(0).size(), std::vector<int>(m_CurrShape.size()));

    for (size_t y = 0; y < m_CurrShape.size(); ++y)
    {
        for (size_t x = 0; x < m_CurrShape.at(y).size(); ++x)
        {
            result.at(x).at(m_CurrShape.size() - y - 1) = m_CurrShape.at(y).at(x);
        }
    }

    if (!g_Board.CanPlace(result, m_PosX, m_PosY))
        return;

    m_CurrShape = result;
    m_Width = m_CurrShape.at(0).size();
    m_Height = m_CurrShape.size();
}

Color getBlockColor(BlockType type)
{
    if (type == BlockType::EMPTY)
        return DARKBLUE;

    return BlockDesc[type].Color;
}

void DrawBlock(int x, int y, Color fg, Color border)
{
    float posX = x * g_Board.c_CellSize;
    float posY = y * g_Board.c_CellSize;
    float size = g_Board.c_CellSize;
    DrawRectangle(posX, posY, size, size, fg);
    DrawRectangleLinesEx({.x = posX, .y = posY, .width = size, .height = size}, 2, border);
}

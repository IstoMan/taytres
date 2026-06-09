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

int Block::GhostY() const
{
    int y = m_PosY;
    while (g_Board.CanPlace(m_CurrShape, m_PosX, y + 1))
        y++;
    return y;
}

void Block::DrawGhost()
{
    const int gy = GhostY();
    if (gy <= m_PosY)
        return;

    const float size = g_Board.c_CellSize;
    for (size_t sj = 0; sj < m_CurrShape.size(); sj++)
    {
        for (size_t si = 0; si < m_CurrShape[sj].size(); si++)
        {
            if (m_CurrShape[sj][si] == 0)
                continue;

            const float px = g_Board.c_OriginX + (m_PosX + static_cast<int>(si)) * size;
            const float py = g_Board.c_OriginY + (gy + static_cast<int>(sj)) * size;
            DrawRectangleLinesEx({.x = px + 3, .y = py + 3, .width = size - 6, .height = size - 6}, 2,
                                 Fade(m_Info.Color, 0.45f));
        }
    }
}

Color getBlockColor(BlockType type)
{
    if (type == BlockType::EMPTY)
        return DARKBLUE;

    return BlockDesc[type].Color;
}

void DrawCell(float px, float py, float size, Color fg)
{
    const Color light = ColorBrightness(fg, 0.45f);
    const Color dark = ColorBrightness(fg, -0.45f);
    const Color sheen = ColorBrightness(fg, 0.75f);
    const float bevel = size * 0.20f;

    DrawRectangleRec({.x = px, .y = py, .width = size, .height = size}, dark);
    DrawRectangleRec({.x = px, .y = py, .width = size - bevel, .height = size - bevel}, light);
    DrawRectangleRec({.x = px + bevel, .y = py + bevel, .width = size - 2 * bevel, .height = size - 2 * bevel}, fg);
    DrawRectangleRec({.x = px + bevel * 0.5f, .y = py + bevel * 0.5f, .width = bevel * 0.7f, .height = bevel * 0.7f},
                     sheen);
    DrawRectangleLinesEx({.x = px, .y = py, .width = size, .height = size}, 1, Fade(BLACK, 0.6f));
}

void DrawBlock(int x, int y, Color fg, Color border)
{
    const float size = g_Board.c_CellSize;
    const float px = g_Board.c_OriginX + x * size;
    const float py = g_Board.c_OriginY + y * size;
    DrawCell(px, py, size, fg);
}

void DrawShapePreview(const std::vector<std::vector<int>> &shape, Color color, float px, float py, float cell)
{
    for (size_t sj = 0; sj < shape.size(); sj++)
    {
        for (size_t si = 0; si < shape[sj].size(); si++)
        {
            if (shape[sj][si] == 0)
                continue;

            DrawCell(px + static_cast<int>(si) * cell, py + static_cast<int>(sj) * cell, cell, color);
        }
    }
}

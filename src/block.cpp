#include "block.hpp"
#include "board.hpp"
#include <vector>

Block::Block(BlockType type)
{
    m_Type = type;
    m_Info = GetBlockInfo(type);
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

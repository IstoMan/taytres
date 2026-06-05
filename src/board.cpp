#include "board.hpp"
#include <print>

void Board::Set(const std::vector<std::vector<int>> &shape, int posX, int posY, BlockType type)
{
    for (int sj = 0; sj < static_cast<int>(shape.size()); sj++)
    {
        for (int si = 0; si < static_cast<int>(shape[sj].size()); si++)
        {
            if (shape[sj][si] == 0)
                continue;

            Put(posX + si, posY + sj, type);
        }
    }
}

void Board::Put(int x, int y, BlockType type)
{
    m_Board.at(y).at(x) = type;
}

void Board::Print()
{
    std::println("----------START----------");
    for (const auto &r : g_Board.m_Board)
    {
        for (const auto &c : r)
        {
            std::print("{} ", int(c));
        }
        std::println();
    }
    std::println("----------END----------");
}

Board g_Board = {};

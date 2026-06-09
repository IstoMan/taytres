#include "board.hpp"
#include "block.hpp"
#include <print>

void Board::Set(const std::vector<std::vector<int>> &shape, int posX, int posY, BlockType type)
{
    for (size_t sj = 0; sj < shape.size(); sj++)
    {
        for (size_t si = 0; si < shape[sj].size(); si++)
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

void Board::Draw()
{
    for (int j = 0; const auto &r : g_Board.m_Board)
    {
        for (int i = 0; const auto &c : r)
        {
            DrawBlock(i, j, getBlockColor(c));
            ++i;
        }
        ++j;
    }
}

void Board::Print()
{
    std::println("----------START----------");
    for (const auto &r : m_Board)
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

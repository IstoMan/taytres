#include "board.hpp"
#include "block.hpp"
#include <algorithm>
#include <print>

bool Board::CanPlace(const std::vector<std::vector<int>> &shape, int posX, int posY)
{
    for (size_t sj = 0; sj < shape.size(); sj++)
    {
        for (size_t si = 0; si < shape[sj].size(); si++)
        {
            if (shape[sj][si] == 0)
                continue;

            const int x = posX + static_cast<int>(si);
            const int y = posY + static_cast<int>(sj);

            if (x < 0 || x >= c_NumCols || y < 0 || y >= c_NumRows)
                return false;

            if (At(x, y) != BlockType::EMPTY)
                return false;
        }
    }

    return true;
}

int Board::ClearFullRows()
{
    int clearedRows = 0;

    for (int row = c_NumRows - 1; row >= 0; row--)
    {
        const bool isFull = std::ranges::all_of(m_Board[row], [](BlockType cell) { return cell != BlockType::EMPTY; });
        if (!isFull)
            continue;

        for (int dst = row; dst > 0; dst--)
        {
            m_Board[dst] = m_Board[dst - 1];
        }

        m_Board[0].fill(BlockType::EMPTY);
        clearedRows++;
        row++;
    }

    return clearedRows;
}

void Board::Reset()
{
    for (auto &row : m_Board)
    {
        row.fill(BlockType::EMPTY);
    }
}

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

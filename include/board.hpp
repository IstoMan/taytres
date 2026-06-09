#pragma once
#include <array>
#include <raylib.h>
#include <vector>

enum class BlockType
{
    EMPTY = 0,
    I,
    J,
    L,
    O,
    S,
    T,
    Z
};

struct Board
{
    static constexpr int c_CellSize = 50;
    static constexpr int c_NumRows = 20;
    static constexpr int c_NumCols = 10;
    static constexpr int c_OriginX = 40;
    static constexpr int c_OriginY = 60;
    std::array<std::array<BlockType, c_NumCols>, c_NumRows> m_Board = {};

    BlockType peekBelow(int x, int y)
    {
        return At(x, y + 1);
    }

    BlockType At(int x, int y)
    {
        return m_Board.at(y).at(x);
    }

    bool CanPlace(const std::vector<std::vector<int>> &shape, int posX, int posY);
    int ClearFullRows();
    void Reset();
    void Put(int x, int y, BlockType type);
    void Set(const std::vector<std::vector<int>> &shape, int posX, int posY, BlockType type);
    void Print();
    void Draw();
};

extern Board g_Board;

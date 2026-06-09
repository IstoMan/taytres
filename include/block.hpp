#pragma once
#include "board.hpp"
#include "timer.hpp"
#include <raylib.h>
#include <unordered_map>
#include <vector>

struct BlockInfo
{
    std::vector<std::vector<int>> Shape;
    Color Color;
};

extern std::unordered_map<BlockType, BlockInfo> BlockDesc;

class Block
{
    BlockInfo m_Info;
    BlockType m_Type;
    std::vector<std::vector<int>> m_CurrShape;
    int m_Width;
    int m_Height;
    int m_PosX = 3, m_PosY = 0;
    Timer m_FallTimer{1.0f};
    Timer m_MoveTimer{0.2f};
    bool m_ShouldMove = true;

  public:
    Block(BlockType type);
    void Update(float dt);
    void Rotate();
    void Move(float dt);
    void Draw();

    bool IsMoving()
    {
        return m_ShouldMove;
    }

    std::tuple<int, int> getPosition()
    {
        return {m_PosX, m_PosY};
    }

    std::tuple<int, int> getSize()
    {
        return {m_Width, m_Height};
    }
};

void DrawBlock(int x, int y, Color fg, Color border = BLACK);

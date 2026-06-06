#pragma once
#include "board.hpp"
#include "timer.hpp"
#include <raylib.h>
#include <vector>

class Block
{
    // 1 1 0
    // 0 1 1
    //
    // 1 0
    // 1 1
    // 0 1
    const std::vector<std::vector<int>> m_Shape = {{1, 1, 0}, {0, 1, 1}};
    std::vector<std::vector<int>> m_CurrShape = m_Shape;
    int m_Width = m_Shape[0].size();
    int m_Height = m_Shape.size();
    int m_PosX = 3, m_PosY = 0;
    Timer m_FallTimer{1.0f};
    BlockType m_Type = BlockType::Z;
    bool m_ShouldMove = true;

  public:
    void Update(float dt);
    void Rotate();
    void Move();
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

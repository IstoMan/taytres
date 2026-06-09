#pragma once
#include "board.hpp"
#include "tetromino.hpp"
#include <vector>

class Block
{
    BlockInfo m_Info;
    BlockType m_Type;
    std::vector<std::vector<int>> m_CurrShape;
    int m_Width;
    int m_Height;
    int m_PosX = 3, m_PosY = 0;
    bool m_Locked = false;

  public:
    explicit Block(BlockType type);
    void Rotate();
    bool Move(int dx, int dy);
    void HardDrop();
    int GhostY() const;

    bool IsLocked() const
    {
        return m_Locked;
    }

    void Lock()
    {
        m_Locked = true;
    }

    std::tuple<int, int> getPosition() const
    {
        return {m_PosX, m_PosY};
    }

    std::tuple<int, int> getSize() const
    {
        return {m_Width, m_Height};
    }

    const std::vector<std::vector<int>> &getShape() const
    {
        return m_CurrShape;
    }

    BlockType getType() const
    {
        return m_Type;
    }
};

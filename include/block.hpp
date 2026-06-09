#pragma once
#include "board.hpp"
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
    bool m_Locked = false;

  public:
    explicit Block(BlockType type);
    void Rotate();
    bool Move(int dx, int dy);
    void HardDrop();
    void Draw();
    void DrawGhost();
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

Color getBlockColor(BlockType type);
void DrawCell(float px, float py, float size, Color fg);
void DrawBlock(int x, int y, Color fg, Color border = BLACK);
void DrawShapePreview(const std::vector<std::vector<int>> &shape, Color color, float px, float py, float cell);

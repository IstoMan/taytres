#pragma once
#include "board.hpp"
#include <raylib.h>
#include <vector>

struct BlockInfo
{
    std::vector<std::vector<int>> Shape;
    Color Color;
};

const BlockInfo &GetBlockInfo(BlockType type);

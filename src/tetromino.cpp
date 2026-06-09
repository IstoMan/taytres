#include "tetromino.hpp"
#include <array>

namespace
{
const std::array<BlockInfo, 8> c_BlockInfo = {
    BlockInfo{.Shape = {}, .Color = DARKBLUE},
    BlockInfo{.Shape = {{1, 1, 1, 1}}, .Color = SKYBLUE},
    BlockInfo{.Shape = {{1, 0, 0}, {1, 1, 1}}, .Color = BLUE},
    BlockInfo{.Shape = {{0, 0, 1}, {1, 1, 1}}, .Color = ORANGE},
    BlockInfo{.Shape = {{1, 1}, {1, 1}}, .Color = YELLOW},
    BlockInfo{.Shape = {{0, 1, 1}, {1, 1, 0}}, .Color = GREEN},
    BlockInfo{.Shape = {{0, 1, 0}, {1, 1, 1}}, .Color = PURPLE},
    BlockInfo{.Shape = {{1, 1, 0}, {0, 1, 1}}, .Color = RED},
};
} // namespace

const BlockInfo &GetBlockInfo(BlockType type)
{
    return c_BlockInfo.at(static_cast<size_t>(type));
}

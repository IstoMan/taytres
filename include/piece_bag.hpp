#pragma once
#include "board.hpp"
#include <array>
#include <random>

class PieceBag
{
    std::array<BlockType, 7> m_Bag = {
        BlockType::I, BlockType::J, BlockType::L, BlockType::O, BlockType::S, BlockType::T, BlockType::Z,
    };
    size_t m_Index = m_Bag.size();
    std::mt19937 m_Rng{std::random_device{}()};

  public:
    void Refill();
    BlockType Next();
};

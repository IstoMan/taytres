#include "piece_bag.hpp"
#include <algorithm>

void PieceBag::Refill()
{
    m_Bag = {
        BlockType::I, BlockType::J, BlockType::L, BlockType::O, BlockType::S, BlockType::T, BlockType::Z,
    };
    std::shuffle(m_Bag.begin(), m_Bag.end(), m_Rng);
    m_Index = 0;
}

BlockType PieceBag::Next()
{
    if (m_Index >= m_Bag.size())
        Refill();

    return m_Bag[m_Index++];
}

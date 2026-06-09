#pragma once
#include "block.hpp"
#include "piece_bag.hpp"
#include "timer.hpp"
#include <memory>

class Game
{
    std::unique_ptr<Block> m_ActiveBlock;
    PieceBag m_Randomizer;
    BlockType m_NextType = BlockType::I;
    Timer m_FallTimer{0.8f};
    int m_Score = 0;
    int m_Lines = 0;
    int m_Level = 1;
    bool m_GameOver = false;

    bool CanPlaceActive() const;
    void SpawnBlock();
    void LockActiveBlock();
    static int ScoreForLines(int cleared);
    static float FallSpeedForLevel(int level);

  public:
    Game();

    void Reset();
    void HandleInput();
    void Update(float dt);

    const Block &ActiveBlock() const;
    BlockType NextType() const;
    int Score() const;
    int Lines() const;
    int Level() const;
    bool IsGameOver() const;
};

#include "game.hpp"
#include "board.hpp"
#include <algorithm>
#include <raylib.h>

Game::Game()
{
    Reset();
}

void Game::Reset()
{
    g_Board.Reset();
    m_Score = 0;
    m_Lines = 0;
    m_Level = 1;
    m_GameOver = false;
    m_FallTimer.SetDuration(FallSpeedForLevel(m_Level));
    m_FallTimer.Reset();
    m_Randomizer.Refill();
    m_NextType = m_Randomizer.Next();
    SpawnBlock();
}

void Game::HandleInput()
{
    if (m_GameOver)
    {
        if (IsKeyPressed(KEY_R))
            Reset();
        return;
    }

    if (IsKeyPressed(KEY_LEFT))
        m_ActiveBlock->Move(-1, 0);
    if (IsKeyPressed(KEY_RIGHT))
        m_ActiveBlock->Move(1, 0);
    if (IsKeyPressed(KEY_UP))
        m_ActiveBlock->Rotate();
    if (IsKeyPressed(KEY_SPACE))
        m_ActiveBlock->HardDrop();
    if (IsKeyPressed(KEY_DOWN) && m_ActiveBlock->Move(0, 1))
        m_Score += 1;
}

void Game::Update(float dt)
{
    if (m_GameOver)
        return;

    m_FallTimer.Step(dt);
    if (m_FallTimer.isDone())
    {
        if (!m_ActiveBlock->Move(0, 1))
            m_ActiveBlock->Lock();
        m_FallTimer.Reset();
    }

    if (m_ActiveBlock->IsLocked())
        LockActiveBlock();
}

const Block &Game::ActiveBlock() const
{
    return *m_ActiveBlock;
}

BlockType Game::NextType() const
{
    return m_NextType;
}

int Game::Score() const
{
    return m_Score;
}

int Game::Lines() const
{
    return m_Lines;
}

int Game::Level() const
{
    return m_Level;
}

bool Game::IsGameOver() const
{
    return m_GameOver;
}

bool Game::CanPlaceActive() const
{
    const auto [x, y] = m_ActiveBlock->getPosition();
    return g_Board.CanPlace(m_ActiveBlock->getShape(), x, y);
}

void Game::SpawnBlock()
{
    m_ActiveBlock = std::make_unique<Block>(m_NextType);
    m_NextType = m_Randomizer.Next();
    if (!CanPlaceActive())
    {
        m_GameOver = true;
    }
}

void Game::LockActiveBlock()
{
    const auto [x, y] = m_ActiveBlock->getPosition();
    g_Board.Set(m_ActiveBlock->getShape(), x, y, m_ActiveBlock->getType());
    const int cleared = g_Board.ClearFullRows();
    m_Lines += cleared;
    m_Score += ScoreForLines(cleared);
    m_Level = m_Lines / 10 + 1;
    m_FallTimer.SetDuration(FallSpeedForLevel(m_Level));
    SpawnBlock();
}

int Game::ScoreForLines(int cleared)
{
    switch (cleared)
    {
    case 1:
        return 100;
    case 2:
        return 300;
    case 3:
        return 500;
    case 4:
        return 800;
    default:
        return 0;
    }
}

float Game::FallSpeedForLevel(int level)
{
    return std::max(0.1f, 0.8f - static_cast<float>(level - 1) * 0.07f);
}

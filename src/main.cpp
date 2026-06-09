#include "block.hpp"
#include "board.hpp"
#include "timer.hpp"
#include <array>
#include <memory>
#include <random>
#include <raylib.h>

namespace
{
constexpr int c_ScreenWidth = 720;
constexpr int c_ScreenHeight = 1280;
constexpr int c_BoardPixelWidth = Board::c_CellSize * Board::c_NumCols;
constexpr int c_SidebarX = c_BoardPixelWidth + 24;

BlockType RandomBlockType()
{
    static std::mt19937 rng(std::random_device{}());
    static constexpr std::array<BlockType, 7> types = {
        BlockType::I, BlockType::J, BlockType::L, BlockType::O, BlockType::S, BlockType::T, BlockType::Z,
    };
    std::uniform_int_distribution<size_t> dist(0, types.size() - 1);
    return types[dist(rng)];
}

struct GameState
{
    std::unique_ptr<Block> ActiveBlock;
    Timer FallTimer{0.8f};
    int Score = 0;
    int Lines = 0;
    bool GameOver = false;

    void Reset()
    {
        g_Board.Reset();
        Score = 0;
        Lines = 0;
        GameOver = false;
        FallTimer.Reset();
        SpawnBlock();
    }

    void SpawnBlock()
    {
        ActiveBlock = std::make_unique<Block>(RandomBlockType());
        if (!CanPlaceActive())
        {
            GameOver = true;
        }
    }

    bool CanPlaceActive()
    {
        const auto [x, y] = ActiveBlock->getPosition();
        return g_Board.CanPlace(ActiveBlock->getShape(), x, y);
    }

    void LockActiveBlock()
    {
        const auto [x, y] = ActiveBlock->getPosition();
        g_Board.Set(ActiveBlock->getShape(), x, y, ActiveBlock->getType());
        const int cleared = g_Board.ClearFullRows();
        Lines += cleared;
        Score += ScoreForLines(cleared);
        SpawnBlock();
    }

    static int ScoreForLines(int cleared)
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
};
} // namespace

int main(void)
{
    InitWindow(c_ScreenWidth, c_ScreenHeight, "Taytris");
    SetTargetFPS(60);

    GameState game;
    game.Reset();

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        if (game.GameOver)
        {
            if (IsKeyPressed(KEY_R))
                game.Reset();
        }
        else
        {
            if (IsKeyPressed(KEY_LEFT))
                game.ActiveBlock->Move(-1, 0);
            if (IsKeyPressed(KEY_RIGHT))
                game.ActiveBlock->Move(1, 0);
            if (IsKeyPressed(KEY_UP))
                game.ActiveBlock->Rotate();
            if (IsKeyPressed(KEY_SPACE))
                game.ActiveBlock->HardDrop();
            if (IsKeyPressed(KEY_DOWN) && game.ActiveBlock->Move(0, 1))
                game.Score += 1;

            game.FallTimer.Step(dt);
            if (game.FallTimer.isDone())
            {
                if (!game.ActiveBlock->Move(0, 1))
                    game.ActiveBlock->Lock();
                game.FallTimer.Reset();
            }

            if (game.ActiveBlock->IsLocked())
                game.LockActiveBlock();
        }

        BeginDrawing();
        ClearBackground(BLUE);

        g_Board.Draw();
        if (!game.GameOver)
            game.ActiveBlock->Draw();

        DrawText(TextFormat("Score: %d", game.Score), c_SidebarX, 40, 28, WHITE);
        DrawText(TextFormat("Lines: %d", game.Lines), c_SidebarX, 80, 28, WHITE);

        if (game.GameOver)
        {
            DrawText("GAME OVER", c_SidebarX, 160, 28, RED);
            DrawText("Press R", c_SidebarX, 200, 24, WHITE);
        }

        EndDrawing();
    }

    CloseWindow();
}

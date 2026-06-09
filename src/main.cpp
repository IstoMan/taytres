#include "block.hpp"
#include "board.hpp"
#include "timer.hpp"
#include <algorithm>
#include <array>
#include <memory>
#include <random>
#include <raylib.h>

namespace
{
constexpr int c_BoardW = Board::c_NumCols * Board::c_CellSize;
constexpr int c_BoardH = Board::c_NumRows * Board::c_CellSize;
constexpr int c_PanelX = Board::c_OriginX + c_BoardW + 40;
constexpr int c_ScreenWidth = c_PanelX + 320;
constexpr int c_ScreenHeight = Board::c_OriginY + c_BoardH + 60;
constexpr int c_PanelW = c_ScreenWidth - c_PanelX - 40;

struct PieceBag
{
    std::array<BlockType, 7> Bag = {
        BlockType::I, BlockType::J, BlockType::L, BlockType::O, BlockType::S, BlockType::T, BlockType::Z,
    };
    size_t Index = Bag.size();
    std::mt19937 Rng{std::random_device{}()};

    void Refill()
    {
        Bag = {
            BlockType::I, BlockType::J, BlockType::L, BlockType::O, BlockType::S, BlockType::T, BlockType::Z,
        };
        std::shuffle(Bag.begin(), Bag.end(), Rng);
        Index = 0;
    }

    BlockType Next()
    {
        if (Index >= Bag.size())
            Refill();

        return Bag[Index++];
    }
};

float FallSpeedForLevel(int level)
{
    return std::max(0.1f, 0.8f - static_cast<float>(level - 1) * 0.07f);
}

void DrawLabeledBox(const char *label, const char *value, int x, int y, int w, int h)
{
    DrawRectangleRec({.x = (float)x, .y = (float)y, .width = (float)w, .height = (float)h}, Color{20, 20, 30, 255});
    DrawRectangleLinesEx({.x = (float)x, .y = (float)y, .width = (float)w, .height = (float)h}, 2, GRAY);
    DrawText(label, x + 14, y + 10, 22, GRAY);
    DrawText(value, x + 14, y + 38, 36, WHITE);
}

void DrawNextBox(BlockType next, int x, int y, int w, int h)
{
    DrawRectangleRec({.x = (float)x, .y = (float)y, .width = (float)w, .height = (float)h}, Color{20, 20, 30, 255});
    DrawRectangleLinesEx({.x = (float)x, .y = (float)y, .width = (float)w, .height = (float)h}, 2, GRAY);
    DrawText("NEXT", x + 14, y + 10, 22, GRAY);

    const auto &shape = BlockDesc[next].Shape;
    const float cell = 36.0f;
    const float shapeW = static_cast<float>(shape[0].size()) * cell;
    const float shapeH = static_cast<float>(shape.size()) * cell;
    const float px = x + (w - shapeW) / 2.0f;
    const float py = y + 44 + (h - 44 - shapeH) / 2.0f;
    DrawShapePreview(shape, BlockDesc[next].Color, px, py, cell);
}

void DrawGameOver(int score)
{
    DrawRectangleRec({.x = Board::c_OriginX, .y = Board::c_OriginY, .width = c_BoardW, .height = c_BoardH},
                     Fade(BLACK, 0.78f));

    const int cx = Board::c_OriginX + c_BoardW / 2;
    const int cy = Board::c_OriginY + c_BoardH / 2;

    const char *title = "GAME OVER";
    const int titleSize = 60;
    DrawText(title, cx - MeasureText(title, titleSize) / 2, cy - 110, titleSize, RED);

    const char *scoreText = TextFormat("Score: %d", score);
    const int scoreSize = 36;
    DrawText(scoreText, cx - MeasureText(scoreText, scoreSize) / 2, cy - 10, scoreSize, WHITE);

    const char *hint = "Press R to Restart";
    const int hintSize = 28;
    DrawText(hint, cx - MeasureText(hint, hintSize) / 2, cy + 60, hintSize, LIGHTGRAY);
}

struct GameState
{
    std::unique_ptr<Block> ActiveBlock;
    PieceBag Randomizer;
    BlockType NextType = BlockType::I;
    Timer FallTimer{0.8f};
    int Score = 0;
    int Lines = 0;
    int Level = 1;
    bool GameOver = false;

    void Reset()
    {
        g_Board.Reset();
        Score = 0;
        Lines = 0;
        Level = 1;
        GameOver = false;
        FallTimer.SetDuration(FallSpeedForLevel(Level));
        FallTimer.Reset();
        Randomizer.Refill();
        NextType = Randomizer.Next();
        SpawnBlock();
    }

    void SpawnBlock()
    {
        ActiveBlock = std::make_unique<Block>(NextType);
        NextType = Randomizer.Next();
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
        Level = Lines / 10 + 1;
        FallTimer.SetDuration(FallSpeedForLevel(Level));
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
        ClearBackground(Color{10, 10, 15, 255});

        g_Board.Draw();
        if (!game.GameOver)
        {
            game.ActiveBlock->DrawGhost();
            game.ActiveBlock->Draw();
        }

        DrawNextBox(game.NextType, c_PanelX, Board::c_OriginY, c_PanelW, 200);
        DrawLabeledBox("SCORE", TextFormat("%d", game.Score), c_PanelX, Board::c_OriginY + 230, c_PanelW, 90);
        DrawLabeledBox("LINES", TextFormat("%d", game.Lines), c_PanelX, Board::c_OriginY + 340, c_PanelW, 90);
        DrawLabeledBox("LEVEL", TextFormat("%d", game.Level), c_PanelX, Board::c_OriginY + 450, c_PanelW, 90);

        if (game.GameOver)
            DrawGameOver(game.Score);

        EndDrawing();
    }

    CloseWindow();
}

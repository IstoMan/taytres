#include "renderer.hpp"
#include "board.hpp"
#include "layout.hpp"
#include "tetromino.hpp"
#include <raylib.h>

namespace
{
Color GetBlockColor(BlockType type)
{
    return GetBlockInfo(type).Color;
}

void DrawCell(float px, float py, float size, Color fg)
{
    const Color light = ColorBrightness(fg, 0.45f);
    const Color dark = ColorBrightness(fg, -0.45f);
    const Color sheen = ColorBrightness(fg, 0.75f);
    const float bevel = size * 0.20f;

    DrawRectangleRec({.x = px, .y = py, .width = size, .height = size}, dark);
    DrawRectangleRec({.x = px, .y = py, .width = size - bevel, .height = size - bevel}, light);
    DrawRectangleRec({.x = px + bevel, .y = py + bevel, .width = size - 2 * bevel, .height = size - 2 * bevel}, fg);
    DrawRectangleRec({.x = px + bevel * 0.5f, .y = py + bevel * 0.5f, .width = bevel * 0.7f, .height = bevel * 0.7f},
                     sheen);
    DrawRectangleLinesEx({.x = px, .y = py, .width = size, .height = size}, 1, Fade(BLACK, 0.6f));
}

void DrawBlockCell(int x, int y, Color fg)
{
    const float size = Layout::CellSize;
    const float px = Layout::BoardOriginX + x * size;
    const float py = Layout::BoardOriginY + y * size;
    DrawCell(px, py, size, fg);
}

void DrawShapePreview(const std::vector<std::vector<int>> &shape, Color color, float px, float py, float cell)
{
    for (size_t sj = 0; sj < shape.size(); sj++)
    {
        for (size_t si = 0; si < shape[sj].size(); si++)
        {
            if (shape[sj][si] == 0)
                continue;

            DrawCell(px + static_cast<int>(si) * cell, py + static_cast<int>(sj) * cell, cell, color);
        }
    }
}

void DrawBoard(const Board &board)
{
    const float cell = Layout::CellSize;
    DrawRectangleRec({.x = Layout::BoardOriginX,
                      .y = Layout::BoardOriginY,
                      .width = Layout::BoardWidth,
                      .height = Layout::BoardHeight},
                     Color{15, 15, 25, 255});

    for (int j = 0; j < Board::c_NumRows; j++)
    {
        for (int i = 0; i < Board::c_NumCols; i++)
        {
            const BlockType c = board.m_Board[j][i];
            if (c == BlockType::EMPTY)
            {
                const float px = Layout::BoardOriginX + i * cell;
                const float py = Layout::BoardOriginY + j * cell;
                DrawRectangleLinesEx({.x = px, .y = py, .width = cell, .height = cell}, 1, Color{40, 40, 55, 255});
            }
            else
            {
                DrawBlockCell(i, j, GetBlockColor(c));
            }
        }
    }

    DrawRectangleLinesEx({.x = Layout::BoardOriginX - 3,
                          .y = Layout::BoardOriginY - 3,
                          .width = Layout::BoardWidth + 6,
                          .height = Layout::BoardHeight + 6},
                         3, LIGHTGRAY);
}

void DrawBlock(const Block &block)
{
    const auto [posX, posY] = block.getPosition();
    const auto &shape = block.getShape();
    const Color color = GetBlockInfo(block.getType()).Color;

    for (size_t sj = 0; sj < shape.size(); sj++)
    {
        for (size_t si = 0; si < shape[sj].size(); si++)
        {
            if (shape[sj][si] == 0)
                continue;

            DrawBlockCell(posX + static_cast<int>(si), posY + static_cast<int>(sj), color);
        }
    }
}

void DrawGhost(const Block &block)
{
    const auto [posX, posY] = block.getPosition();
    const int ghostY = block.GhostY();
    if (ghostY <= posY)
        return;

    const auto &shape = block.getShape();
    const Color color = GetBlockInfo(block.getType()).Color;
    const float size = Layout::CellSize;

    for (size_t sj = 0; sj < shape.size(); sj++)
    {
        for (size_t si = 0; si < shape[sj].size(); si++)
        {
            if (shape[sj][si] == 0)
                continue;

            const float px = Layout::BoardOriginX + (posX + static_cast<int>(si)) * size;
            const float py = Layout::BoardOriginY + (ghostY + static_cast<int>(sj)) * size;
            DrawRectangleLinesEx({.x = px + 3, .y = py + 3, .width = size - 6, .height = size - 6}, 2,
                                 Fade(color, 0.45f));
        }
    }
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

    const auto &info = GetBlockInfo(next);
    const float cell = 36.0f;
    const float shapeW = static_cast<float>(info.Shape[0].size()) * cell;
    const float shapeH = static_cast<float>(info.Shape.size()) * cell;
    const float px = x + (w - shapeW) / 2.0f;
    const float py = y + 44 + (h - 44 - shapeH) / 2.0f;
    DrawShapePreview(info.Shape, info.Color, px, py, cell);
}

void DrawGameOver(int score)
{
    DrawRectangleRec({.x = Layout::BoardOriginX,
                      .y = Layout::BoardOriginY,
                      .width = Layout::BoardWidth,
                      .height = Layout::BoardHeight},
                     Fade(BLACK, 0.78f));

    const int cx = Layout::BoardOriginX + Layout::BoardWidth / 2;
    const int cy = Layout::BoardOriginY + Layout::BoardHeight / 2;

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
} // namespace

void Renderer::DrawGame(const Game &game)
{
    DrawBoard(g_Board);
    if (!game.IsGameOver())
    {
        DrawGhost(game.ActiveBlock());
        DrawBlock(game.ActiveBlock());
    }

    DrawNextBox(game.NextType(), Layout::PanelX, Layout::BoardOriginY, Layout::PanelWidth, 200);
    DrawLabeledBox("SCORE", TextFormat("%d", game.Score()), Layout::PanelX, Layout::BoardOriginY + 230,
                   Layout::PanelWidth, 90);
    DrawLabeledBox("LINES", TextFormat("%d", game.Lines()), Layout::PanelX, Layout::BoardOriginY + 340,
                   Layout::PanelWidth, 90);
    DrawLabeledBox("LEVEL", TextFormat("%d", game.Level()), Layout::PanelX, Layout::BoardOriginY + 450,
                   Layout::PanelWidth, 90);

    if (game.IsGameOver())
        DrawGameOver(game.Score());
}

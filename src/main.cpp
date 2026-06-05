#include "block.hpp"
#include "board.hpp"
#include <raylib.h>

void DrawBlock(int x, int y, Color color)
{
    float posX = x * g_Board.c_CellSize;
    float posY = y * g_Board.c_CellSize;
    float size = g_Board.c_CellSize;
    DrawRectangleGradientV(posX, posY, size, size, color, WHITE);
    DrawRectangleLinesEx({.x = posX, .y = posY, .width = size, .height = size}, 2, BLACK);
}

int main(void)
{
    InitWindow(720, 1280, "Taytris");
    Block block;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        if (block.IsMoving())
        {
            block.Update(dt);
        }

        BeginDrawing();
        ClearBackground(BLUE);

        for (int j = 0; const auto &r : g_Board.m_Board)
        {
            for (int i = 0; const auto &c : r)
            {
                switch (c)
                {
                case BlockType::EMPTY:
                    // DrawBlock(i, j, BLACK);
                    DrawRectangle(i * g_Board.c_CellSize, j * g_Board.c_CellSize, g_Board.c_CellSize,
                                  g_Board.c_CellSize, BLACK);
                    break;
                case BlockType::Z:
                    // DrawRectangle(i * g_Board.c_CellSize, j * g_Board.c_CellSize, g_Board.c_CellSize,
                    //               g_Board.c_CellSize, RED);
                    DrawBlock(i, j, RED);
                    break;
                default:
                    DrawRectangle(i * g_Board.c_CellSize, j * g_Board.c_CellSize, g_Board.c_CellSize,
                                  g_Board.c_CellSize, PINK);
                    break;
                }
                ++i;
            }
            ++j;
        }

        if (block.IsMoving())
        {
            block.Draw();
        }

        EndDrawing();
    }

    CloseWindow();
}

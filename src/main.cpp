#include "block.hpp"
#include "board.hpp"
#include <raylib.h>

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
                    DrawRectangle(i * g_Board.c_CellSize, j * g_Board.c_CellSize, g_Board.c_CellSize,
                                  g_Board.c_CellSize, BLACK);
                    break;
                case BlockType::Z:
                    DrawBlock(i, j, RED);
                    break;
                default:
                    DrawBlock(i, j, PINK);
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

#include "block.hpp"
#include "board.hpp"
#include <raylib.h>

int main(void)
{
    InitWindow(720, 1280, "Taytris");
    Block block({{0, 0}, {0, 0}}, BlockType::O);

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        BeginDrawing();
        ClearBackground(BLUE);

        g_Board.Draw();

        if (block.IsMoving())
        {
            block.Update(dt);
            block.Draw();
        }

        EndDrawing();
    }

    CloseWindow();
}

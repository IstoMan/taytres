#include "game.hpp"
#include "layout.hpp"
#include "renderer.hpp"
#include <raylib.h>

int main(void)
{
    InitWindow(Layout::ScreenWidth, Layout::ScreenHeight, "Taytris");
    SetTargetFPS(60);

    Game game;

    while (!WindowShouldClose())
    {
        game.HandleInput();
        game.Update(GetFrameTime());

        BeginDrawing();
        ClearBackground(Color{10, 10, 15, 255});

        Renderer::DrawGame(game);

        EndDrawing();
    }

    CloseWindow();
}

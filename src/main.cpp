#include <algorithm>
#include <array>
#include <print>
#include <raylib.h>

struct Board
{

    static constexpr int c_CellSize = 60;
    static constexpr int c_NumRows = 20;
    static constexpr int c_NumCols = 10;
    std::array<std::array<int, c_NumCols>, c_NumRows> m_Board = {};
};

Board g_Board = {};

class Block
{
    std::array<std::array<int, 4>, 2> m_Shape = {{{0, 0, 0, 0}, {1, 1, 1, 1}}};
    int m_PosX = -1, m_PosY = -1;

  public:
    void Draw(int x, int y)
    {
        std::println("<{}, {}>", g_Board.c_NumRows, g_Board.c_NumCols);
        m_PosX = std::min(x, g_Board.c_NumCols);
        m_PosY = std::min(y, g_Board.c_NumRows);

        for (int sj = 0; sj < static_cast<int>(m_Shape.size()); sj++)
        {
            for (int si = 0; si < static_cast<int>(m_Shape[sj].size()); si++)
            {
                if (m_Shape[sj][si] == 1)
                {
                    const int i = m_PosX + si;
                    const int j = m_PosY + sj;
                    DrawRectangle(i * g_Board.c_CellSize, j * g_Board.c_CellSize, g_Board.c_CellSize,
                                  g_Board.c_CellSize, RED);
                }
            }
        }
    }
};

int main(void)
{
    InitWindow(720, 1280, "Taytris");
    Block block;

    int x = 0, y = 0;
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(BLUE);

        // taking the rows out
        for (int j = 0; const std::array<int, 10> &r : g_Board.m_Board)
        {
            // the columns of the row
            for (int i = 0; const int &_ : r)
            {
                DrawRectangle(i * g_Board.c_CellSize, j * g_Board.c_CellSize, g_Board.c_CellSize, g_Board.c_CellSize,
                              PINK);
                ++i;
            }
            ++j;
        }

        if (IsKeyPressed(KEY_RIGHT))
        {
            x++;
        }
        else if (IsKeyPressed(KEY_LEFT))
        {
            x--;
        }
        else if (IsKeyPressed(KEY_UP))
        {
            y--;
        }
        else if (IsKeyPressed(KEY_DOWN))
        {
            y++;
        }

        block.Draw(x, y);

        EndDrawing();
    }

    CloseWindow();
}

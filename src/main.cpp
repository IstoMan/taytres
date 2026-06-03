#include <algorithm>
#include <array>
#include <raylib.h>

constexpr int CELL_SIZE = 60;
constexpr int ROWS = 20;
constexpr int COLS = 10;

constexpr std::array<std::array<int, COLS>, ROWS> board = {};

class Block
{
    std::array<std::array<int, 4>, 4> m_Shape = {{{1, 1}, {}}};
    int m_PosX = -1, m_PosY = -1;

  public:
    void Draw(int x, int y)
    {
        m_PosX = std::min(x++, COLS);
        m_PosY = std::min(y++, ROWS);

        for (int j = m_PosY; j < m_PosY + 2; j++)
        {
            for (int i = m_PosX; i < m_PosX + 2; i++)
            {
                DrawRectangle(i * CELL_SIZE, j * CELL_SIZE, CELL_SIZE, CELL_SIZE, RED);
            }
        }
    }
};

int main(void)
{
    InitWindow(720, 1280, "Taytris");
    Block b;

    int x = 0, y = 0;
    while (!WindowShouldClose())
    {
        BeginDrawing();

        // taking the rows out
        for (int j = 0; const std::array<int, 10> &r : board)
        {
            // the columns of the row
            for (int i = 0; const int &_ : r)
            {
                DrawRectangle(i * CELL_SIZE, j * CELL_SIZE, CELL_SIZE, CELL_SIZE, PINK);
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

        b.Draw(x, y);

        ClearBackground(BLUE);

        EndDrawing();
    }

    CloseWindow();
}

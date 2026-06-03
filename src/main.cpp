#include <algorithm>
#include <array>
#include <print>
#include <raylib.h>
#include <tuple>
#include <vector>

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
    const std::vector<std::vector<int>> m_Shape = {{1, 1, 1, 1}};
    const int m_Width = m_Shape[0].size();
    const int m_Height = m_Shape.size();
    int m_PosX = 3, m_PosY = 0;

  public:
    void Move()
    {
        const int shapeW = static_cast<int>(m_Shape[0].size());
        const int shapeH = static_cast<int>(m_Shape.size());
        const int maxX = g_Board.c_NumCols - shapeW;
        const int maxY = g_Board.c_NumRows - shapeH;
        if (IsKeyPressed(KEY_RIGHT))
            m_PosX = std::clamp(m_PosX + 1, 0, maxX);
        else if (IsKeyPressed(KEY_LEFT))
            m_PosX = std::clamp(m_PosX - 1, 0, maxX);
        else if (IsKeyPressed(KEY_UP))
            m_PosY = std::clamp(m_PosY - 1, 0, maxY);
        else if (IsKeyPressed(KEY_DOWN))
            m_PosY = std::clamp(m_PosY + 1, 0, maxY);
    }

    void Draw()
    {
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

    std::tuple<int, int> getPosition()
    {
        return {m_PosX, m_PosY};
    }

    std::tuple<int, int> getSize()
    {
        return {m_Width, m_Height};
    }
};

int main(void)
{
    InitWindow(720, 1280, "Taytris");
    Block block;

    while (!WindowShouldClose())
    {
        // update
        block.Move();

        // draw
        BeginDrawing();
        ClearBackground(BLUE);

        // taking the rows out
        for (int j = 0; const auto &r : g_Board.m_Board)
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

        block.Draw();

        EndDrawing();
    }

    CloseWindow();
}

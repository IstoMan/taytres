#include <algorithm>
#include <array>
#include <print>
#include <raylib.h>
#include <tuple>
#include <vector>

enum class BlockType
{
    EMPTY = 0,
    I,
    J,
    L,
    O,
    S,
    T,
    Z
};

struct Board
{
    static constexpr int c_CellSize = 60;
    static constexpr int c_NumRows = 20;
    static constexpr int c_NumCols = 10;
    std::array<std::array<BlockType, c_NumCols>, c_NumRows> m_Board = {BlockType::EMPTY};
};

Board g_Board = {};

class Timer
{
  private:
    float m_Duration;
    float m_CurrentTime = 0;
    bool m_Done = false;

  public:
    Timer(float duration) : m_Duration(duration)
    {
    }

    void Step(float dt)
    {
        m_CurrentTime += dt;
        if (m_CurrentTime >= m_Duration)
        {
            m_CurrentTime -= m_Duration;
            m_Done = true;
        }
    }

    bool isDone()
    {
        return m_Done;
    }

    void Reset()
    {
        m_CurrentTime = 0;
        m_Done = false;
    }

    float getDuration()
    {
        return m_Duration;
    }
};

class Block
{
    const std::vector<std::vector<int>> m_Shape = {{1, 1, 0}, {0, 1, 1}};
    const int m_Width = m_Shape[0].size();
    const int m_Height = m_Shape.size();
    int m_PosX = 3, m_PosY = 15;
    Timer t = Timer(1);

  public:
    void Update(float dt)
    {
        if (m_PosY + m_Height < g_Board.c_NumRows)
        {
            t.Step(dt);

            if (t.isDone())
            {
                m_PosY++;
                t.Reset();
            }
            Move();
        }
    }

    void Rotate()
    {
    }

    void Move()
    {
        const int maxX = g_Board.c_NumCols - m_Width;
        const int maxY = g_Board.c_NumRows - m_Height;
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
        float dt = GetFrameTime();
        block.Update(dt);

        // draw
        BeginDrawing();
        ClearBackground(BLUE);

        // taking the rows out
        for (int j = 0; const auto &r : g_Board.m_Board)
        {
            // the columns of the row
            for (int i = 0; const auto &c : r)
            {
                switch (c)
                {
                case BlockType::EMPTY:
                    DrawRectangle(i * g_Board.c_CellSize, j * g_Board.c_CellSize, g_Board.c_CellSize,
                                  g_Board.c_CellSize, BLACK);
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

        block.Draw();

        EndDrawing();
    }

    CloseWindow();
}

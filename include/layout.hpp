#pragma once
#include "board.hpp"

namespace Layout
{
inline constexpr int CellSize = 50;
inline constexpr int BoardOriginX = 40;
inline constexpr int BoardOriginY = 60;
inline constexpr int BoardWidth = Board::c_NumCols * CellSize;
inline constexpr int BoardHeight = Board::c_NumRows * CellSize;
inline constexpr int PanelX = BoardOriginX + BoardWidth + 40;
inline constexpr int ScreenWidth = PanelX + 320;
inline constexpr int ScreenHeight = BoardOriginY + BoardHeight + 60;
inline constexpr int PanelWidth = ScreenWidth - PanelX - 40;
} // namespace Layout

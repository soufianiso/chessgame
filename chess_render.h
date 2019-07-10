#ifndef CHESS_RENDER_H
#define CHESS_RENDER_H

#include "chess_types.h"
#include "raylib/src/raylib.h"

// Rendering functions
void DrawChessBoard(void);
void DrawPieces(void);

// Utility functions for rendering
Color GetSquareColor(int row, int col);
Color GetPieceColor(PieceColor color);

#endif // CHESS_RENDER_H

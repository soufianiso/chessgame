#include "chess_render.h"
#include "chess_game.h"

// Draw the chess board
void DrawChessBoard(void) {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            Color squareColor = GetSquareColor(row, col);
            
            // Highlight selected square
            if (g_gameState->pieceSelected && 
                row == g_gameState->selectedRow && 
                col == g_gameState->selectedCol) {
                squareColor = YELLOW;
            }
            
            DrawRectangle(
                BOARD_OFFSET_X + col * SQUARE_SIZE,
                BOARD_OFFSET_Y + row * SQUARE_SIZE,
                SQUARE_SIZE,
                SQUARE_SIZE,
                squareColor
            );
            
            // Draw border
            DrawRectangleLines(
                BOARD_OFFSET_X + col * SQUARE_SIZE,
                BOARD_OFFSET_Y + row * SQUARE_SIZE,
                SQUARE_SIZE,
                SQUARE_SIZE,
                DARKGRAY
            );
        }
    }
}

// Draw the chess pieces
void DrawPieces(void) {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            ChessPiece piece = g_gameState->board[row][col];
            if (piece.type != EMPTY) {
                char symbol = GetPieceSymbol(piece);
                Color pieceColor = GetPieceColor(piece.color);
                
                // Draw piece as text
                int x = BOARD_OFFSET_X + col * SQUARE_SIZE + SQUARE_SIZE/2 - 15;
                int y = BOARD_OFFSET_Y + row * SQUARE_SIZE + SQUARE_SIZE/2 - 15;
                
                DrawText(TextFormat("%c", symbol), x, y, 30, pieceColor);
            }
        }
    }
}

// Get square color (checkerboard pattern)
Color GetSquareColor(int row, int col) {
    return ((row + col) % 2 == 0) ? BEIGE : BROWN;
}

// Get piece color for rendering
Color GetPieceColor(PieceColor color) {
    return (color == PIECE_WHITE) ? WHITE : BLACK;
}

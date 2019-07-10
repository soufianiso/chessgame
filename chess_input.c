#include "chess_input.h"
#include "chess_game.h"
#include "raylib/src/raylib.h"

void HandleInput(void) {
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        Vector2 mousePos = GetMousePosition();
        if (mousePos.x >= BOARD_OFFSET_X && 
            mousePos.x < BOARD_OFFSET_X + 8 * SQUARE_SIZE &&
            mousePos.y >= BOARD_OFFSET_Y && 
            mousePos.y < BOARD_OFFSET_Y + 8 * SQUARE_SIZE) {
            
            int col = (int)(mousePos.x - BOARD_OFFSET_X) / SQUARE_SIZE;
            int row = (int)(mousePos.y - BOARD_OFFSET_Y) / SQUARE_SIZE;
            
            if (!g_gameState->pieceSelected) {
                // Select a piece
                ChessPiece piece = g_gameState->board[row][col];
                if (piece.type != EMPTY && 
                    ((g_gameState->whiteToMove && piece.color == PIECE_WHITE) ||
                     (!g_gameState->whiteToMove && piece.color == PIECE_BLACK))) {
                    g_gameState->selectedRow = row;
                    g_gameState->selectedCol = col;
                    g_gameState->pieceSelected = true;
                }
            } else {
                // Try to move the piece
                if (row != g_gameState->selectedRow || col != g_gameState->selectedCol) {
                    // Check if the move is valid
                    if (IsValidMove(g_gameState->selectedRow, g_gameState->selectedCol, row, col)) {
                        // Check if destination has opponent's piece or it's empty
                        ChessPiece targetPiece = g_gameState->board[row][col];
                        ChessPiece movingPiece = g_gameState->board[g_gameState->selectedRow][g_gameState->selectedCol];
                        
                        if (targetPiece.type == EMPTY || targetPiece.color != movingPiece.color) {
                            // Move piece
                            g_gameState->board[row][col] = movingPiece;
                            g_gameState->board[g_gameState->selectedRow][g_gameState->selectedCol] = (ChessPiece){EMPTY, PIECE_WHITE};
                            
                            // Switch turns
                            g_gameState->whiteToMove = !g_gameState->whiteToMove;
                        }
                    }
                }
                
                g_gameState->pieceSelected = false;
                g_gameState->selectedRow = -1;
                g_gameState->selectedCol = -1;
            }
        }
    }
}

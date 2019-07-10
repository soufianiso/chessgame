#ifndef CHESS_GAME_H
#define CHESS_GAME_H

#include "chess_types.h"
#include "arena/arena.h"

// Global game state and arena
extern Arena g_arena;
extern GameState *g_gameState;

// Game initialization and management
void InitChessGame(void);

// Move validation functions
bool IsValidMove(int fromRow, int fromCol, int toRow, int toCol);
bool IsPathClear(int fromRow, int fromCol, int toRow, int toCol);

// Piece-specific move validation
bool IsValidPawnMove(int fromRow, int fromCol, int toRow, int toCol, PieceColor color);
bool IsValidRookMove(int fromRow, int fromCol, int toRow, int toCol);
bool IsValidKnightMove(int fromRow, int fromCol, int toRow, int toCol);
bool IsValidBishopMove(int fromRow, int fromCol, int toRow, int toCol);
bool IsValidQueenMove(int fromRow, int fromCol, int toRow, int toCol);
bool IsValidKingMove(int fromRow, int fromCol, int toRow, int toCol);

// Utility functions
char GetPieceSymbol(ChessPiece piece);

#endif // CHESS_GAME_H

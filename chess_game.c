#include "chess_game.h"
#include <stdlib.h>

Arena g_arena;
GameState *g_gameState;

void InitChessGame(void) {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            g_gameState->board[row][col].type = EMPTY;
            g_gameState->board[row][col].color = PIECE_WHITE;
        }
    }
    
    // Set up  white pieces(bottom)
    g_gameState->board[7][0] = (ChessPiece){ROOK, PIECE_WHITE};
    g_gameState->board[7][1] = (ChessPiece){KNIGHT, PIECE_WHITE};
    g_gameState->board[7][2] = (ChessPiece){BISHOP, PIECE_WHITE};
    g_gameState->board[7][3] = (ChessPiece){QUEEN, PIECE_WHITE};
    g_gameState->board[7][4] = (ChessPiece){KING, PIECE_WHITE};
    g_gameState->board[7][5] = (ChessPiece){BISHOP, PIECE_WHITE};
    g_gameState->board[7][6] = (ChessPiece){KNIGHT, PIECE_WHITE};
    g_gameState->board[7][7] = (ChessPiece){ROOK, PIECE_WHITE};
    
    // White pawns
    for (int col = 0; col < 8; col++) {
        g_gameState->board[6][col] = (ChessPiece){PAWN, PIECE_WHITE};
    }
    
    // Set up black pieces (top)
    g_gameState->board[0][0] = (ChessPiece){ROOK, PIECE_BLACK};
    g_gameState->board[0][1] = (ChessPiece){KNIGHT, PIECE_BLACK};
    g_gameState->board[0][2] = (ChessPiece){BISHOP, PIECE_BLACK};
    g_gameState->board[0][3] = (ChessPiece){QUEEN, PIECE_BLACK};
    g_gameState->board[0][4] = (ChessPiece){KING, PIECE_BLACK};
    g_gameState->board[0][5] = (ChessPiece){BISHOP, PIECE_BLACK};
    g_gameState->board[0][6] = (ChessPiece){KNIGHT, PIECE_BLACK};
    g_gameState->board[0][7] = (ChessPiece){ROOK, PIECE_BLACK};
    
    // Black pawns
    for (int col = 0; col < 8; col++) {
        g_gameState->board[1][col] = (ChessPiece){PAWN, PIECE_BLACK};
    }
    
    // Initialize game state
    g_gameState->whiteToMove = true;
    g_gameState->selectedRow = -1;
    g_gameState->selectedCol = -1;
    g_gameState->pieceSelected = false;
}

bool IsValidMove(int fromRow, int fromCol, int toRow, int toCol) {
    if (toRow < 0 || toRow >= 8 || toCol < 0 || toCol >= 8) {
        return false;
    }
    
    ChessPiece piece = g_gameState->board[fromRow][fromCol];
    
    switch (piece.type) {
        case PAWN:
            return IsValidPawnMove(fromRow, fromCol, toRow, toCol, piece.color);
        case ROOK:
            return IsValidRookMove(fromRow, fromCol, toRow, toCol) && 
                   IsPathClear(fromRow, fromCol, toRow, toCol);
        case KNIGHT:
            return IsValidKnightMove(fromRow, fromCol, toRow, toCol);
        case BISHOP:
            return IsValidBishopMove(fromRow, fromCol, toRow, toCol) && 
                   IsPathClear(fromRow, fromCol, toRow, toCol);
        case QUEEN:
            return IsValidQueenMove(fromRow, fromCol, toRow, toCol) && 
                   IsPathClear(fromRow, fromCol, toRow, toCol);
        case KING:
            return IsValidKingMove(fromRow, fromCol, toRow, toCol);
        default:
            return false;
    }
}

bool IsPathClear(int fromRow, int fromCol, int toRow, int toCol) {
    int rowDir = (toRow > fromRow) ? 1 : (toRow < fromRow) ? -1 : 0;
    int colDir = (toCol > fromCol) ? 1 : (toCol < fromCol) ? -1 : 0;
    
    int currentRow = fromRow + rowDir;
    int currentCol = fromCol + colDir;
    
    while (currentRow != toRow || currentCol != toCol) {
        if (g_gameState->board[currentRow][currentCol].type != EMPTY) {
            return false;
        }
        currentRow += rowDir;
        currentCol += colDir;
    }
    
    return true;
}

bool IsValidPawnMove(int fromRow, int fromCol, int toRow, int toCol, PieceColor color) {
    int direction = (color == PIECE_WHITE) ? -1 : 1; // White moves up (negative), black moves down (positive)
    int startRow = (color == PIECE_WHITE) ? 6 : 1;
    
    if (fromCol == toCol) {
        if (toRow == fromRow + direction && g_gameState->board[toRow][toCol].type == EMPTY) {
            return true;
        }
        if (fromRow == startRow && toRow == fromRow + 2 * direction && 
            g_gameState->board[toRow][toCol].type == EMPTY) {
            return true;
        }
    }
    else if (abs(fromCol - toCol) == 1 && toRow == fromRow + direction) {
        ChessPiece target = g_gameState->board[toRow][toCol];
        if (target.type != EMPTY && target.color != color) {
            return true;
        }
    }
    
    return false;
}

bool IsValidRookMove(int fromRow, int fromCol, int toRow, int toCol) {
    return (fromRow == toRow) || (fromCol == toCol);
}

bool IsValidKnightMove(int fromRow, int fromCol, int toRow, int toCol) {
    int rowDiff = abs(toRow - fromRow);
    int colDiff = abs(toCol - fromCol);
    
    return (rowDiff == 2 && colDiff == 1) || (rowDiff == 1 && colDiff == 2);
}

bool IsValidBishopMove(int fromRow, int fromCol, int toRow, int toCol) {
    return abs(toRow - fromRow) == abs(toCol - fromCol);
}

bool IsValidQueenMove(int fromRow, int fromCol, int toRow, int toCol) {
    return IsValidRookMove(fromRow, fromCol, toRow, toCol) || 
           IsValidBishopMove(fromRow, fromCol, toRow, toCol);
}

bool IsValidKingMove(int fromRow, int fromCol, int toRow, int toCol) {
    int rowDiff = abs(toRow - fromRow);
    int colDiff = abs(toCol - fromCol);
    
    return rowDiff <= 1 && colDiff <= 1 && (rowDiff != 0 || colDiff != 0);
}

// Get piece symbol for display
char GetPieceSymbol(ChessPiece piece) {
    switch (piece.type) {
        case PAWN: return (piece.color == PIECE_WHITE) ? 'P' : 'p';
        case ROOK: return (piece.color == PIECE_WHITE) ? 'R' : 'r';
        case KNIGHT: return (piece.color == PIECE_WHITE) ? 'N' : 'n';
        case BISHOP: return (piece.color == PIECE_WHITE) ? 'B' : 'b';
        case QUEEN: return (piece.color == PIECE_WHITE) ? 'Q' : 'q';
        case KING: return (piece.color == PIECE_WHITE) ? 'K' : 'k';
        default: return ' ';
    }
}

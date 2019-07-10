#ifndef CHESS_TYPES_H
#define CHESS_TYPES_H

#include <stdbool.h>

#define BOARD_SIZE 8
#define SQUARE_SIZE 80
#define BOARD_OFFSET_X 50
#define BOARD_OFFSET_Y 50
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 700

typedef enum {
    EMPTY = 0,
    PAWN = 1,
    ROOK = 2,
    KNIGHT = 3,
    BISHOP = 4,
    QUEEN = 5,
    KING = 6
} PieceType;

typedef enum {
    PIECE_WHITE = 0,
    PIECE_BLACK = 1
} PieceColor;

typedef struct {
    PieceType type;
    PieceColor color;
} ChessPiece;

typedef struct {
    ChessPiece board[8][8];
    bool whiteToMove;
    int selectedRow;
    int selectedCol;
    bool pieceSelected;
} GameState;


#endif // CHESS_TYPES_H

#include "arena/arena.h"
#include "raylib/src/raylib.h"
#include <stdio.h>

#include "chess_types.h"
#include "chess_game.h"
#include "chess_render.h"
#include "chess_input.h"

int main(void) {
    g_arena = arena_init(0);
    
    g_gameState = (GameState*)arena_alloc(&g_arena, sizeof(GameState));
    if (g_gameState == NULL) {
       printf("Failed to allocate game state!\n");
        return -1;
    }
    
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "game");
    SetTargetFPS(60);
    
    // Initialize chess game
    InitChessGame();

    while (!WindowShouldClose()) {
        HandleInput();

        
        BeginDrawing();
        ClearBackground(RAYWHITE);
        
        DrawChessBoard();
        DrawPieces();
        
        // Draw UI info
        DrawText(g_gameState->whiteToMove ? "White to move" : "Black to move", 
                 10, 10, 20, DARKGRAY);
        DrawText("Click to select/move pieces", 10, WINDOW_HEIGHT - 30, 16, GRAY);
        
        EndDrawing();
    }
    
    // Cleanup
    CloseWindow();
    arena_free(&g_arena);
    
    return 0;
}


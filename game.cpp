#include "game.h"

#include "bishoppiece.h"
#include "kingpiece.h"
#include "knightpiece.h"
#include "queenpiece.h"
#include "raylib.h"
#include "rookpiece.h"

#define TILE_SIZE 100
#define BOARD_SIZE 8

Game::Game() : currentPlayer('W'), moveCount(0) {
    // initializeBoard();
}

Game::~Game() {
    board.cleanup();
}

void Game::initializeBoard() {
    // Clear the board first
    board.cleanup();
    
    // Initialize pawns in standard chess starting positions
    for (int col = 0; col < 8; ++col) {
        // Black pawns on row 1 (second rank from black's perspective)
        board.placePiece(new PawnPiece(col, 1, 'B', &board), col, 1);

        // White pawns on row 6 (second rank from white's perspective)
        board.placePiece(new PawnPiece(col, 6, 'W', &board), col, 6);
    }
    board.placePiece(new RookPiece(6,0,'B', &board), 0, 0);
    board.placePiece(new KnightPiece(1,0,'B', &board), 1, 0);
    board.placePiece(new BishopPiece(2,0,'B', &board), 2, 0);
    board.placePiece(new KingPiece(3,0,'B', &board), 3, 0);
    board.placePiece(new QueenPiece(4,0,'B', &board), 4, 0);
    board.placePiece(new BishopPiece(5,0,'B', &board), 5, 0);
    board.placePiece(new KnightPiece(6,0,'B', &board), 6, 0);
    board.placePiece(new RookPiece(6,0,'B', &board), 7, 0);

    board.placePiece(new RookPiece(6,0,'W', &board), 0, 7);
    board.placePiece(new KnightPiece(1,7,'W', &board), 1, 7);
    board.placePiece(new BishopPiece(2,7,'W', &board), 2, 7);
    board.placePiece(new KingPiece(3,7,'W', &board), 3, 7);
    board.placePiece(new QueenPiece(4,7,'W', &board), 4, 7);
    board.placePiece(new BishopPiece(5,7,'W', &board), 5, 7);
    board.placePiece(new KnightPiece(6,7,'W', &board), 6, 7);
    board.placePiece(new RookPiece(6,0,'W', &board), 7, 7);

    // Clear en passant target
    board.enPassantTarget = {-1, -1};
    board.draw();
}

void Game::switchPlayer() {
    currentPlayer = (currentPlayer == 'W') ? 'B' : 'W';
    moveCount++;
}

void Game::run() {
    const int screenWidth = TILE_SIZE * BOARD_SIZE;
    const int screenHeight = TILE_SIZE * BOARD_SIZE + 50; // Extra space for UI

    InitWindow(screenWidth, screenHeight, "Chess Game - Raylib");
    SetTargetFPS(60);

    // Initialize board (only once)
    initializeBoard();

    // Main game loop
    while (!WindowShouldClose()) {
        update();
        render();
    }

    CloseWindow();
}

void Game::update() {
    // Handle piece dragging
    board.handleDragAll();
    
    // Additional game logic can be added here
    // - Check for checkmate
    // - Validate moves
    // - Handle turn switching
    // - etc.
}

void Game::render() {
    BeginDrawing();
    ClearBackground(RAYWHITE);

    // Draw the board and pieces
    board.draw();
    board.drawAllPieces();
    
    // Draw game info
    DrawText(TextFormat("Current Player: %c", currentPlayer), 10, TILE_SIZE * BOARD_SIZE + 10, 20, BLACK);
    DrawText(TextFormat("Move Count: %d", moveCount), 200, TILE_SIZE * BOARD_SIZE + 10, 20, BLACK);
    
    // Draw en passant info for debugging
    if (board.enPassantTarget.first != -1) {
        DrawText(TextFormat("En Passant: (%d, %d)", board.enPassantTarget.first, board.enPassantTarget.second), 
                 400, TILE_SIZE * BOARD_SIZE + 10, 20, BLUE);
    }

    EndDrawing();
}

bool Game::isGameOver() const {
    // Simple game over condition - can be expanded
    return false; // For now, game never ends
}
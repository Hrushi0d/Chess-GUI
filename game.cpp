#include "game.h"

#include "bishoppiece.h"
#include "kingpiece.h"
#include "knightpiece.h"
#include "queenpiece.h"
#include "raylib.h"
#include "rookpiece.h"

#define TILE_SIZE 100
#define BOARD_SIZE 8

Game::Game() : currentPlayer('W'), moveCount(0), promotionPending(false), promotionX(-1), promotionY(-1) {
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

    // Fixed piece placement - coordinates were swapped in constructor calls
    // Black pieces on row 0
    board.placePiece(new RookPiece(0, 0, 'B', &board), 0, 0);
    board.placePiece(new KnightPiece(1, 0, 'B', &board), 1, 0);
    board.placePiece(new BishopPiece(2, 0, 'B', &board), 2, 0);
    board.placePiece(new QueenPiece(3, 0, 'B', &board), 3, 0);
    board.placePiece(new KingPiece(4, 0, 'B', &board), 4, 0);
    board.placePiece(new BishopPiece(5, 0, 'B', &board), 5, 0);
    board.placePiece(new KnightPiece(6, 0, 'B', &board), 6, 0);
    board.placePiece(new RookPiece(7, 0, 'B', &board), 7, 0);

    // White pieces on row 7
    board.placePiece(new RookPiece(0, 7, 'W', &board), 0, 7);
    board.placePiece(new KnightPiece(1, 7, 'W', &board), 1, 7);
    board.placePiece(new BishopPiece(2, 7, 'W', &board), 2, 7);
    board.placePiece(new QueenPiece(3, 7, 'W', &board), 3, 7);
    board.placePiece(new KingPiece(4, 7, 'W', &board), 4, 7);
    board.placePiece(new BishopPiece(5, 7, 'W', &board), 5, 7);
    board.placePiece(new KnightPiece(6, 7, 'W', &board), 6, 7);
    board.placePiece(new RookPiece(7, 7, 'W', &board), 7, 7);

    // Clear en passant target
    board.enPassantTarget = {-1, -1};
}

void Game::switchPlayer() {
    currentPlayer = (currentPlayer == 'W') ? 'B' : 'W';
    moveCount++;
}

void Game::handlePromotion() {
    if (!promotionPending) return;

    // Simple promotion UI - click to select piece type
    Vector2 mouse = GetMousePosition();

    // Draw promotion options
    int startX = promotionX * TILE_SIZE;
    int startY = (promotionY == 0) ? TILE_SIZE : (7 - 4) * TILE_SIZE; // Show below if promoting to top, above if promoting to bottom

    Rectangle queenRect = {(float)startX, (float)startY, (float)TILE_SIZE, (float)TILE_SIZE};
    Rectangle rookRect = {(float)startX + TILE_SIZE, (float)startY, (float)TILE_SIZE, (float)TILE_SIZE};
    Rectangle bishopRect = {(float)startX, (float)startY + TILE_SIZE, (float)TILE_SIZE, (float)TILE_SIZE};
    Rectangle knightRect = {(float)startX + TILE_SIZE, (float)startY + TILE_SIZE, (float)TILE_SIZE, (float)TILE_SIZE};

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Piece* newPiece = nullptr;
        char side = (promotionY == 0) ? 'W' : 'B';

        if (CheckCollisionPointRec(mouse, queenRect)) {
            newPiece = new QueenPiece(promotionX, promotionY, side, &board);
        } else if (CheckCollisionPointRec(mouse, rookRect)) {
            newPiece = new RookPiece(promotionX, promotionY, side, &board);
        } else if (CheckCollisionPointRec(mouse, bishopRect)) {
            newPiece = new BishopPiece(promotionX, promotionY, side, &board);
        } else if (CheckCollisionPointRec(mouse, knightRect)) {
            newPiece = new KnightPiece(promotionX, promotionY, side, &board);
        }

        if (newPiece) {
            // Replace the pawn with the new piece
            if (board.squares[promotionY][promotionX]) {
                delete board.squares[promotionY][promotionX];
            }
            board.squares[promotionY][promotionX] = newPiece;

            promotionPending = false;
            promotionX = -1;
            promotionY = -1;
            switchPlayer();
        }
    }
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
    // Handle pawn promotion first
    if (promotionPending) {
        handlePromotion();
        return; // Don't handle other input during promotion
    }

    // Handle piece dragging
    board.handleDragAll();

    // Check for pawn promotion after moves
    for (int x = 0; x < 8; x++) {
        // Check white pawns reaching rank 8 (y = 0)
        if (board.squares[0][x] && board.squares[0][x]->side == 'W' &&
            board.squares[0][x]->getTextureName().find("PAWN") != std::string::npos) {
            promotionPending = true;
            promotionX = x;
            promotionY = 0;
            return;
        }

        // Check black pawns reaching rank 1 (y = 7)
        if (board.squares[7][x] && board.squares[7][x]->side == 'B' &&
            board.squares[7][x]->getTextureName().find("PAWN") != std::string::npos) {
            promotionPending = true;
            promotionX = x;
            promotionY = 7;
            return;
        }
    }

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

    // Draw promotion UI
    if (promotionPending) {
        int startX = promotionX * TILE_SIZE;
        int startY = (promotionY == 0) ? TILE_SIZE : (7 - 4) * TILE_SIZE;

        // Draw semi-transparent overlay
        DrawRectangle(0, 0, TILE_SIZE * 8, TILE_SIZE * 8, ColorAlpha(BLACK, 0.5f));

        // Draw promotion options
        DrawRectangle(startX, startY, TILE_SIZE * 2, TILE_SIZE * 2, WHITE);
        DrawRectangleLines(startX, startY, TILE_SIZE * 2, TILE_SIZE * 2, BLACK);

        DrawText("Q", startX + TILE_SIZE/2 - 10, startY + TILE_SIZE/2 - 10, 20, BLACK);
        DrawText("R", startX + TILE_SIZE + TILE_SIZE/2 - 10, startY + TILE_SIZE/2 - 10, 20, BLACK);
        DrawText("B", startX + TILE_SIZE/2 - 10, startY + TILE_SIZE + TILE_SIZE/2 - 10, 20, BLACK);
        DrawText("N", startX + TILE_SIZE + TILE_SIZE/2 - 10, startY + TILE_SIZE + TILE_SIZE/2 - 10, 20, BLACK);

        DrawText("Choose promotion piece:", startX, startY - 25, 20, WHITE);
    }

    EndDrawing();
}

bool Game::isGameOver() const {
    // Simple game over condition - can be expanded
    return false; // For now, game never ends
}
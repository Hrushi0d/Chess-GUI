#include "board.h"
#include "piece.h"
#include <raylib.h>

#define TILE_SIZE 100
#define BOARD_SIZE 8

Color lightSquare = {220, 220, 220, 255};  // Off-white
Color darkSquare  = {60, 70, 90, 255};     // Deep navy-gray
Color lightBlue   = {100, 180, 255, 180};  // Electric blue (legal move)
Color darkBlue    = {70, 140, 210, 180};   // Darker electric blue (legal move)
Color lightRed    = {255, 100, 100, 200};  // Bright coral (check)
Color darkRed     = {200, 60, 60, 200};    // Deep coral (check)

Board::Board() = default;


void Board::draw() {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            Color color = ((row + col) % 2 == 0) ? lightSquare : darkSquare;

            // Check if this square should be highlighted for moves
            for (const auto& move : highlightMoves) {
                if (move.first == col && move.second == row) {
                    color = ((row + col) % 2 == 0) ? lightBlue : darkBlue;
                    break;
                }
            }

            // Check if this square should be highlighted for checks
            for (const auto& chk : highlightChecks) {
                if (chk.first == col && chk.second == row) {
                    color = ((row + col) % 2 == 0) ? lightRed : darkRed;
                    break;
                }
            }

            DrawRectangle(col * TILE_SIZE, row * TILE_SIZE, TILE_SIZE, TILE_SIZE, color);
        }
    }
}

void Board::handleDragAll() {
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            if (squares[i][j]) {
                squares[i][j]->handleDrag(TILE_SIZE);
            }
        }
    }
}

void Board::drawAllPieces() {
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            if (squares[i][j]) {
                squares[i][j]->draw(TILE_SIZE);
            }
        }
    }
}

void Board::cleanup() {
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            if (squares[i][j]) {
                delete squares[i][j];
                squares[i][j] = nullptr;
            }
        }
    }
}

void Board::setHighlightMoves(const std::vector<std::pair<int, int>>& moves) {
    highlightMoves = moves;
}

void Board::setHighlightChecks(const std::vector<std::pair<int, int>>& checks) {
    highlightChecks = checks;
}

void Board::placePiece(Piece* piece, int x, int y) {
    if (x >= 0 && x < 8 && y >= 0 && y < 8) {
        // Clean up existing piece if any
        if (squares[y][x]) {
            delete squares[y][x];
        }
        squares[y][x] = piece;
        if (piece) {
            piece->x = x;
            piece->y = y;
        }
    }
}
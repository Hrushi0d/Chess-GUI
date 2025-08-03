#include "board.h"
#include "piece.h"
#include <raylib.h>

#define TILE_SIZE 100
#define BOARD_SIZE 8

Color lightSquare = {240, 217, 181, 255};
Color darkSquare  = {181, 136, 99, 255};
Color lightBlue   = {173, 216, 230, 255};
Color darkBlue    = {0, 0, 139, 255};
Color lightRed    = {255, 182, 193, 255};
Color darkRed     = {139, 0, 0, 255};

Board::Board() {

}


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
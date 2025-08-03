#ifndef BOARD_H
#define BOARD_H

#include <vector>
#include <utility>

class Piece; // Forward declaration

class Board {
public:
    Piece* squares[8][8] = {nullptr};
    std::vector<std::pair<int, int>> highlightMoves;
    std::vector<std::pair<int, int>> highlightChecks;
    std::pair<int, int> enPassantTarget = {-1, -1}; // x, y coordinates for en passant target

    void draw();
    void handleDragAll();
    void drawAllPieces();
    void cleanup();
    Board();

    void setHighlightMoves(const std::vector<std::pair<int, int>>& moves);
    void setHighlightChecks(const std::vector<std::pair<int, int>>& checks);
    
    // Helper function to place a piece on the board
    void placePiece(Piece* piece, int x, int y);
};

#endif // BOARD_H
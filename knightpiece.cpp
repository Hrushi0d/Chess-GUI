//
// Created by lenovo on 8/3/2025.
//

#include "knightpiece.h"

KnightPiece::KnightPiece(int x, int y, char side, Board *board)
    : Piece(x, y, side, board)
{
    loadTexture(KnightPiece::getTextureName());
}

std::string KnightPiece::getTextureName() const {
    return (side == 'W') ? "WKNIGHT.png" : "BKNIGHT.png";
}

std::vector<std::pair<int, int>> KnightPiece::getLegalMoves(Piece* board[8][8]) {
    std::vector<std::pair<int, int>> moves;
    const int offsets[8][2] = {
        {+1, +2}, {+2, +1}, {+2, -1}, {+1, -2},
        {-1, -2}, {-2, -1}, {-2, +1}, {-1, +2}
    };

    for (const auto& offset : offsets) {
        int nx = x + offset[0];
        int ny = y + offset[1];

        // Board bounds check
        if (nx >= 0 && nx < 8 && ny >= 0 && ny < 8) {
            // Either empty square or enemy piece
            if (board[ny][nx] == nullptr || board[ny][nx]->side != side) {
                moves.emplace_back(nx, ny);
            }
        }
    }

    return moves;
}
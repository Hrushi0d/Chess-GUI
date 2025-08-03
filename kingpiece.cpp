//
// Created by lenovo on 8/3/2025.
//

#include "kingpiece.h"
#include "rookpiece.h"

KingPiece::KingPiece(int x, int y, char side, Board *board)
    : Piece(x, y, side, board)
{
    loadTexture(KingPiece::getTextureName());
}

std::string KingPiece::getTextureName() const {
    return (side == 'W') ? "WKING.png" : "BKING.png";
}

std::vector<std::pair<int, int>> KingPiece::getLegalMoves(Piece* board[8][8]) {
    std::vector<std::pair<int, int>> moves;
    const int offsets[8][2] = {
        {+1, +0}, {+1, +1}, {+0, +1}, {-1, +1},
        {-1, +0}, {-1, -1}, {+0, -1}, {+1, -1}
    };

    // Standard one-square king moves
    for (const auto& offset : offsets) {
        int nx = x + offset[0];
        int ny = y + offset[1];

        if (nx >= 0 && nx < 8 && ny >= 0 && ny < 8) {
            if (board[ny][nx] == nullptr || board[ny][nx]->side != side) {
                moves.emplace_back(nx, ny);
            }
        }
    }

    // --- Castling ---
    if (!hasMoved && boardRef) {
        int row = (side == 'W') ? 7 : 0;

        // King-side castling
        if (auto* rook = dynamic_cast<RookPiece*>(board[row][7])) {
            if (!rook->hasMoved &&
                board[row][5] == nullptr && board[row][6] == nullptr) {
                // For simplicity, not checking for check or attacks
                moves.emplace_back(6, row);
                }
        }

        // Queen-side castling
        if (auto* rook = dynamic_cast<RookPiece*>(board[row][0])) {
            if (!rook->hasMoved &&
                board[row][1] == nullptr &&
                board[row][2] == nullptr &&
                board[row][3] == nullptr) {
                moves.emplace_back(2, row);
                }
        }
    }

    return moves;
}

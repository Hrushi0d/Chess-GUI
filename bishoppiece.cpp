//
// Created by lenovo on 8/3/2025.
//

#include "bishoppiece.h"

BishopPiece::BishopPiece(int x, int y, char side, Board *board)
: Piece(x, y, side, board)
{
    loadTexture(BishopPiece::getTextureName());
}

std::string BishopPiece::getTextureName() const {
    return (side == 'W') ? "WBISHOP.png" : "BBISHOP.png";
}

std::vector<std::pair<int, int> > BishopPiece::getLegalMoves(Piece *board[8][8]) {
    std::vector<std::pair<int, int> > moves;
    const int diagonals[4][2] = {
        {+1,+1}, {-1,-1}, {-1,+1}, {+1,-1}
    };
    for (const auto &diagonal : diagonals) {
        for (int i = 1; i <= 8; i++) {
            int nx = x + i * diagonal[0];
            int ny = y + i * diagonal[1];
            if (nx >= 0 && nx < 8 && ny >= 0 && ny < 8) {
                if (board[ny][nx] == nullptr) {
                    moves.emplace_back(nx, ny);
                } else {
                    if (board[ny][nx]->side != side)
                        moves.emplace_back(nx, ny);
                    break;  // Can't go past enemy or own piece
                }
            }else {
                break;
            }
        }
    }
    return moves;
}

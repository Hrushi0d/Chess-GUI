//
// Created by lenovo on 8/3/2025.
//

#include "rookpiece.h"

RookPiece::RookPiece(int x, int y, char side, Board *board)
    : Piece(x, y, side, board)
{
    loadTexture(RookPiece::getTextureName());
}

std::string RookPiece::getTextureName() const {
    return (side == 'W') ? "WROOK.png" : "BROOK.png";
}

std::vector<std::pair<int, int>> RookPiece::getLegalMoves(Piece* board[8][8]) {
    std::vector<std::pair<int, int>> moves;
    const int directions[4][2] = {
        {0, +1}, {0, -1}, {-1, 0}, {+1, 0},
    };
    for (const auto &pair : directions) {
        for (int i = 1; i < 8; i++) {
            int nx = x + i * pair[0];
            int ny = y + i * pair[1];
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
//
// Created by lenovo on 8/3/2025.
//

#ifndef KNIGHTPIECE_H
#define KNIGHTPIECE_H

#include "piece.h"

class KnightPiece : public Piece {
    public:
        KnightPiece(int x, int y, char side, Board *board);
        std::string getTextureName() const override;
        std::vector<std::pair<int, int>> getLegalMoves(Piece *board[8][8]) override;
};



#endif //KNIGHTPIECE_H

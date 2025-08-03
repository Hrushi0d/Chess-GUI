//
// Created by lenovo on 8/3/2025.
//

#ifndef BISHOPPIECE_H
#define BISHOPPIECE_H

#include "piece.h"


class BishopPiece : public Piece{
public:
    BishopPiece(int x, int y, char side, Board* board);
    std::string getTextureName() const override;
    std::vector<std::pair<int, int>> getLegalMoves(Piece* board[8][8]) override;
};



#endif //BISHOPPIECE_H

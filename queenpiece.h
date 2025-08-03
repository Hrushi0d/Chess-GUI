//
// Created by lenovo on 8/3/2025.
//

#ifndef QUEENPIECE_H
#define QUEENPIECE_H
#include "piece.h"


class QueenPiece : public Piece{
public:
    QueenPiece(int x, int y, char side, Board* board);
    std::string getTextureName() const override;
    std::vector<std::pair<int, int>> getLegalMoves(Piece* board[8][8]) override;
};



#endif //QUEENPIECE_H

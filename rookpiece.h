//
// Created by lenovo on 8/3/2025.
//

#ifndef ROOKPIECE_H
#define ROOKPIECE_H
#include "piece.h"


class RookPiece : public Piece{
public:
    bool hasMoved = false;
    RookPiece(int x, int y, char side, Board* board);
    std::string getTextureName() const override;
    std::vector<std::pair<int, int>> getLegalMoves(Piece* board[8][8]) override;
};



#endif //ROOKPIECE_H

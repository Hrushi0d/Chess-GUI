//
// Created by lenovo on 8/3/2025.
//

#ifndef KINGPIECE_H
#define KINGPIECE_H
#include "piece.h"


class KingPiece: public Piece{
public:
    KingPiece(int x, int y, char side, Board* board);
    bool hasMoved = false;
    std::string getTextureName() const override;
    std::vector<std::pair<int, int>> getLegalMoves(Piece* board[8][8]) override;
};


#endif //KINGPIECE_H

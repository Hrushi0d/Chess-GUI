#ifndef PAWNPIECE_H
#define PAWNPIECE_H

#include "piece.h"

class PawnPiece : public Piece {
public:
    bool hasMoved = false;
    
    PawnPiece(int x, int y, char side, Board* board);

    std::string getTextureName() const override;
    std::vector<std::pair<int, int>> getLegalMoves(Piece* board[8][8]) override;
};

#endif // PAWNPIECE_H
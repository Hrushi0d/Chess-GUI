#include "pawnpiece.h"
#include "board.h"

PawnPiece::PawnPiece(int x, int y, char side, Board* board)
    : Piece(x, y, side, board)
{
    loadTexture(PawnPiece::getTextureName());
}

std::string PawnPiece::getTextureName() const {
    return (side == 'W') ? "WPAWN.png" : "BPAWN.png";
}

std::vector<std::pair<int, int>> PawnPiece::getLegalMoves(Piece* board[8][8]) {
    std::vector<std::pair<int, int>> moves;

    int direction = (side == 'W') ? -1 : 1; // White moves up (-1), Black moves down (+1)
    int startRow = (side == 'W') ? 6 : 1;

    // Forward move (one square)
    int nextY = y + direction;
    if (nextY >= 0 && nextY < 8 && board[nextY][x] == nullptr) {
        moves.emplace_back(x, nextY);

        // Double move on first move
        if (!hasMoved && y == startRow) {
            int doubleY = y + 2 * direction;
            if (doubleY >= 0 && doubleY < 8 && board[doubleY][x] == nullptr) {
                moves.emplace_back(x, doubleY);
            }
        }
    }

    // Capture diagonals
    if (nextY >= 0 && nextY < 8) {
        // Left diagonal capture
        if (x - 1 >= 0 && board[nextY][x - 1] != nullptr && board[nextY][x - 1]->side != side) {
            moves.emplace_back(x - 1, nextY);
        }

        // Right diagonal capture
        if (x + 1 < 8 && board[nextY][x + 1] != nullptr && board[nextY][x + 1]->side != side) {
            moves.emplace_back(x + 1, nextY);
        }
    }

    // En passant logic
    if (boardRef && boardRef->enPassantTarget.first != -1) {
        int enPassantX = boardRef->enPassantTarget.first;
        int enPassantY = boardRef->enPassantTarget.second;

        if (nextY == enPassantY && std::abs(x - enPassantX) == 1) {
            // The pawn we are capturing must be behind the en passant square
            Piece* target = board[enPassantY - direction][enPassantX];
            if (target && target->side != side /* and maybe isPawn(target) */) {
                moves.emplace_back(enPassantX, enPassantY);
            }
        }
    }

    return moves;
}
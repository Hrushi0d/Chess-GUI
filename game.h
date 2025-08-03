#ifndef GAME_H
#define GAME_H

#include "board.h"
#include "piece.h"
#include "pawnpiece.h"

class Game {
private:
    Board board;
    char currentPlayer;
    int moveCount;

    void initializeBoard();
    void switchPlayer();

public:
    Game();
    ~Game();
    
    void run();
    void update();
    void render();
    
    // Game state functions
    bool isGameOver() const;
    char getCurrentPlayer() const { return currentPlayer; }
    int getMoveCount() const { return moveCount; }
};

#endif // GAME_H
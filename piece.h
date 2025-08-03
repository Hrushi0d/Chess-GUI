#ifndef PIECE_H
#define PIECE_H

#include <string>
#include <vector>

class Board; // Forward declaration

class Piece {
private:
    struct Texture2DImpl;
    Texture2DImpl* textureImpl;

protected:
    Board* boardRef; // Pointer to board

public:
    int x, y;
    char side;
    bool isDragging = false;

    Piece(int x, int y, char side, Board* board);
    virtual ~Piece();

    virtual std::string getTextureName() const;
    virtual std::vector<std::pair<int, int>> getLegalMoves(Piece* board[8][8]);

    virtual void handleDrag(int tileSize);
    virtual void draw(int tileSize);

protected:
    void loadTexture(const std::string& textureName);
};

#endif // PIECE_H
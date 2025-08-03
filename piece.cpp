#include "piece.h"
#include "board.h"
#include "raylib.h"
#include "pawnpiece.h"
#include "kingpiece.h"
#include "rookpiece.h"
#include <iostream>

struct Piece::Texture2DImpl {
    Texture2D texture;
};

Piece::Piece(int x, int y, char side, Board* board)
    : x(x), y(y), side(side), boardRef(board)
{
    textureImpl = new Texture2DImpl;

    std::string texturePath = "./assets/" + getTextureName();
    // std::cout << "Loading texture: " << texturePath << std::endl;

    textureImpl->texture = LoadTexture(texturePath.c_str());

    // Check if texture loaded successfully
    if (textureImpl->texture.id == 0) {
        // std::cout << "Failed to load texture: " << texturePath << std::endl;
        // Fall back to debug texture
        std::string fallbackPath = std::string("./assets/") + ((side == 'W') ? "WDEBUG.png" : "BDEBUG.png");
        // std::cout << "Trying fallback texture: " << fallbackPath << std::endl;
        textureImpl->texture = LoadTexture(fallbackPath.c_str());
    }

    if (textureImpl->texture.id != 0) {
        SetTextureFilter(textureImpl->texture, TEXTURE_FILTER_BILINEAR);
        // std::cout << "Texture loaded successfully!" << std::endl;
    } else {
        // std::cout << "ERROR: Failed to load any texture!" << std::endl;
    }
}

Piece::~Piece() {
    if (textureImpl) {
        UnloadTexture(textureImpl->texture);
        delete textureImpl;
    }
}

std::string Piece::getTextureName() const {
    return (side == 'W') ? "WDEBUG.png" : "BDEBUG.png";
}

std::vector<std::pair<int, int>> Piece::getLegalMoves(Piece* board[8][8]) {
    // Default debug behavior: can move to any square
    std::vector<std::pair<int, int>> moves;
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            moves.emplace_back(j, i); // x, y format
        }
    }
    return moves;
}

void Piece::handleDrag(int tileSize) {
    Vector2 mouse = GetMousePosition();
    Rectangle bounds = {
        static_cast<float>(x * tileSize),
        static_cast<float>(y * tileSize),
        static_cast<float>(tileSize),
        static_cast<float>(tileSize)
    };

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mouse, bounds)) {
        isDragging = true;
        if (boardRef) {
            boardRef->setHighlightMoves(getLegalMoves(boardRef->squares));
        }
    }

    if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON) && isDragging) {
        int newX = static_cast<int>(mouse.x) / tileSize;
        int newY = static_cast<int>(mouse.y) / tileSize;

        if (newX >= 0 && newX < 8 && newY >= 0 && newY < 8) {
            auto legalMoves = getLegalMoves(boardRef->squares);
            bool isLegalMove = false;
            for (const auto& move : legalMoves) {
                if (move.first == newX && move.second == newY) {
                    isLegalMove = true;
                    break;
                }
            }

            if (isLegalMove) {
                std::string texName = getTextureName();

                // Handle en passant
                bool isEnPassant = false;
                if (boardRef && boardRef->enPassantTarget.first == newX && boardRef->enPassantTarget.second == newY) {
                    if (texName.find("PAWN") != std::string::npos) {
                        isEnPassant = true;
                        int capturedPawnY = (side == 'W') ? newY + 1 : newY - 1;
                        if (capturedPawnY >= 0 && capturedPawnY < 8 && boardRef->squares[capturedPawnY][newX]) {
                            delete boardRef->squares[capturedPawnY][newX];
                            boardRef->squares[capturedPawnY][newX] = nullptr;
                        }
                    }
                }

                // En passant setup
                bool createEnPassant = false;
                if (texName.find("PAWN") != std::string::npos && abs(newY - y) == 2) {
                    createEnPassant = true;
                }

                // === Castling check ===
                bool didCastle = false;
                if (texName.find("KING") != std::string::npos && abs(newX - x) == 2 && y == newY) {
                    // Kingside castling (king moves right)
                    if (newX > x) {
                        int rookX = 7;
                        Piece* rook = boardRef->squares[y][rookX];
                        if (rook) {
                            boardRef->squares[y][rookX] = nullptr;
                            boardRef->placePiece(rook, x + 1, y); // Place rook next to king's original position
                            // Mark rook as moved
                            if (auto* rookPiece = dynamic_cast<RookPiece*>(rook)) {
                                rookPiece->hasMoved = true;
                            }
                        }
                    }
                    // Queenside castling (king moves left)
                    else if (newX < x) {
                        int rookX = 0;
                        Piece* rook = boardRef->squares[y][rookX];
                        if (rook) {
                            boardRef->squares[y][rookX] = nullptr;
                            boardRef->placePiece(rook, x - 1, y); // Place rook next to king's original position
                            // Mark rook as moved
                            if (auto* rookPiece = dynamic_cast<RookPiece*>(rook)) {
                                rookPiece->hasMoved = true;
                            }
                        }
                    }
                    didCastle = true;
                }

                // Remove old position
                if (boardRef) boardRef->squares[y][x] = nullptr;

                // Move the piece
                x = newX;
                y = newY;
                if (boardRef) boardRef->squares[y][x] = this;

                // Mark pieces as moved (for castling and pawn double-move)
                if (auto* pawn = dynamic_cast<PawnPiece*>(this)) {
                    pawn->hasMoved = true;
                } else if (auto* king = dynamic_cast<KingPiece*>(this)) {
                    king->hasMoved = true;
                } else if (auto* rook = dynamic_cast<RookPiece*>(this)) {
                    rook->hasMoved = true;
                }

                // En passant target
                if (boardRef) {
                    boardRef->enPassantTarget = createEnPassant
                        ? std::make_pair(x, (side == 'W') ? y + 1 : y - 1)
                        : std::make_pair(-1, -1);
                }
            }
        }

        isDragging = false;
        if (boardRef) {
            boardRef->setHighlightMoves({});
        }
    }
}


void Piece::draw(int tileSize) {
    if (!textureImpl) return;

    Vector2 pos;
    if (isDragging) {
        pos = GetMousePosition();
        pos.x -= tileSize / 2;
        pos.y -= tileSize / 2;
    } else {
        pos = { static_cast<float>(x * tileSize), static_cast<float>(y * tileSize) };
    }

    float scale = static_cast<float>(tileSize) / textureImpl->texture.width;
    DrawTextureEx(textureImpl->texture, pos, 0.0f, scale, WHITE);
}

void Piece::loadTexture(const std::string& textureName) {
    if (textureImpl) {
        UnloadTexture(textureImpl->texture);
        std::string texturePath = "./assets/" + textureName;
        // std::cout << "Loading texture: " << texturePath << std::endl;

        textureImpl->texture = LoadTexture(texturePath.c_str());

        // Check if texture loaded successfully
        if (textureImpl->texture.id == 0) {
            // std::cout << "Failed to load texture: " << texturePath << std::endl;
            // Fall back to debug texture
            std::string fallbackPath = std::string("./assets/") + ((side == 'W') ? "WDEBUG.png" : "BDEBUG.png");
            // std::cout << "Trying fallback texture: " << fallbackPath << std::endl;
            textureImpl->texture = LoadTexture(fallbackPath.c_str());
        }

        if (textureImpl->texture.id != 0) {
            SetTextureFilter(textureImpl->texture, TEXTURE_FILTER_BILINEAR);
            // std::cout << "Texture loaded successfully!" << std::endl;
        } else {
            // std::cout << "ERROR: Failed to load any texture!" << std::endl;
        }
    }
}
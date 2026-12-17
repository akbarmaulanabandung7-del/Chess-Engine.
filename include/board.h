
#ifndef ACE_BOARD_H
#define ACE_BOARD_H

#include <iostream>
#include <vector>
#include "bitboard.h"

namespace ACE {

enum Color {
    WHITE,
    BLACK,
    COLOR_NB
};

enum PieceType {
    PAWN,
    KNIGHT,
    BISHOP,
    ROOK,
    QUEEN,
    KING,
    PIECE_TYPE_NB
};

struct Move {
    int from;
    int to;
    PieceType promotion = PIECE_TYPE_NB;
    bool enPassant = false;
};

struct Board {
    Bitboard pieces[COLOR_NB][PIECE_TYPE_NB]{};

    int enPassantSquare = -1;

    Bitboard occupied(Color color) const {
        Bitboard result = 0;

        for (int p = 0; p < PIECE_TYPE_NB; ++p) {
            result |= pieces[color][p];
        }

        return result;
    }

    Bitboard allOccupied() const {
        return occupied(WHITE) | occupied(BLACK);
    }
};

void initializeBoard(Board& board);
void printBoard(const Board& board);

std::vector<Move> generatePawnMoves(
    const Board& board,
    Color color
);

std::vector<Move> generateKnightMoves(
    const Board& board,
    Color color
);

std::vector<Move> generateBishopMoves(
    const Board& board,
    Color color
);

std::vector<Move> generateRookMoves(
    const Board& board,
    Color color
);

std::vector<Move> generateQueenMoves(
    const Board& board,
    Color color
);

std::vector<Move> generateKingMoves(
    const Board& board,
    Color color
);

bool isSquareAttacked(
    const Board& board,
    int square,
    Color byColor
);

bool isKingInCheck(
    const Board& board,
    Color color
);

bool makeMove(
    Board& board,
    Move move,
    Color color
);

std::vector<Move> generateLegalMoves(
    const Board& board,
    Color color
);

// GAME END DETECTION
bool isCheckmate(
    const Board& board,
    Color color
);

bool isStalemate(
    const Board& board,
    Color color
);

}

#endif

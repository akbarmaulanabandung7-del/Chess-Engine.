
#ifndef ACE_BOARD_H
#define ACE_BOARD_H

#include <iostream>
#include <string>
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
    bool castling = false;
};

struct Board {
    Bitboard pieces[COLOR_NB][PIECE_TYPE_NB]{};

    int enPassantSquare = -1;

    bool whiteKingSide = true;
    bool whiteQueenSide = true;
    bool blackKingSide = true;
    bool blackQueenSide = true;

    int halfmoveClock = 0;
    int fullmoveNumber = 1;
    Color sideToMove = WHITE;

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

std::vector<Move> generatePawnMoves(const Board&, Color);
std::vector<Move> generateKnightMoves(const Board&, Color);
std::vector<Move> generateBishopMoves(const Board&, Color);
std::vector<Move> generateRookMoves(const Board&, Color);
std::vector<Move> generateQueenMoves(const Board&, Color);
std::vector<Move> generateKingMoves(const Board&, Color);

bool isSquareAttacked(const Board&, int square, Color byColor);
bool isKingInCheck(const Board&, Color);
bool makeMove(Board&, Move, Color);

std::vector<Move> generateLegalMoves(const Board&, Color);

bool isCheckmate(const Board&, Color);
bool isStalemate(const Board&, Color);

bool loadFEN(Board& board, const std::string& fen);
std::string generateFEN(const Board& board, Color sideToMove);

}

#endif

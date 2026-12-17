
#include <iostream>
#include <cstdlib>
#include "board.h"

namespace ACE {

void initializeBoard(Board& board) {
    board = Board{};

    // WHITE
    board.pieces[WHITE][ROOK]   = bit(A1) | bit(H1);
    board.pieces[WHITE][KNIGHT] = bit(B1) | bit(G1);
    board.pieces[WHITE][BISHOP] = bit(C1) | bit(F1);
    board.pieces[WHITE][QUEEN]  = bit(D1);
    board.pieces[WHITE][KING]   = bit(E1);
    board.pieces[WHITE][PAWN]   = 0x000000000000FF00ULL;

    // BLACK
    board.pieces[BLACK][ROOK]   = bit(A8) | bit(H8);
    board.pieces[BLACK][KNIGHT] = bit(B8) | bit(G8);
    board.pieces[BLACK][BISHOP] = bit(C8) | bit(F8);
    board.pieces[BLACK][QUEEN]  = bit(D8);
    board.pieces[BLACK][KING]   = bit(E8);
    board.pieces[BLACK][PAWN]   = 0x00FF000000000000ULL;
}

void printBoard(const Board& board) {
    const char symbols[COLOR_NB][PIECE_TYPE_NB] = {
        {'P', 'N', 'B', 'R', 'Q', 'K'},
        {'p', 'n', 'b', 'r', 'q', 'k'}
    };

    std::cout << "\n";

    for (int rank = 7; rank >= 0; --rank) {
        std::cout << rank + 1 << "  ";

        for (int file = 0; file < 8; ++file) {
            int square = rank * 8 + file;
            char symbol = '.';

            for (int color = 0; color < COLOR_NB; ++color) {
                for (int piece = 0; piece < PIECE_TYPE_NB; ++piece) {
                    if (board.pieces[color][piece] & bit(square)) {
                        symbol = symbols[color][piece];
                    }
                }
            }

            std::cout << symbol << " ";
        }

        std::cout << "\n";
    }

    std::cout << "   a b c d e f g h\n\n";
}

bool makeMove(Board& board, Move move, Color color) {
    if (move.from < 0 || move.from >= 64 ||
        move.to < 0 || move.to >= 64 ||
        move.from == move.to) {
        return false;
    }

    Bitboard fromBit = bit(move.from);
    Bitboard toBit = bit(move.to);

    int movingPiece = -1;

    for (int piece = 0; piece < PIECE_TYPE_NB; ++piece) {
        if (board.pieces[color][piece] & fromBit) {
            movingPiece = piece;
            break;
        }
    }

    if (movingPiece == -1) {
        return false;
    }

    Color enemy = (color == WHITE) ? BLACK : WHITE;

    if (board.occupied(color) & toBit) {
        return false;
    }

    int capturedSquare = move.to;

    if (move.enPassant) {
        if (movingPiece != PAWN ||
            move.to != board.enPassantSquare ||
            (board.allOccupied() & toBit)) {
            return false;
        }

        capturedSquare = move.to -
            ((color == WHITE) ? 8 : -8);

        if (capturedSquare < 0 || capturedSquare >= 64 ||
            !(board.pieces[enemy][PAWN] & bit(capturedSquare))) {
            return false;
        }
    }

    int capturedPiece = -1;

    for (int piece = 0; piece < PIECE_TYPE_NB; ++piece) {
        if (board.pieces[enemy][piece] & bit(capturedSquare)) {
            capturedPiece = piece;
            break;
        }
    }

    if (move.enPassant && capturedPiece != PAWN) {
        return false;
    }

    if (move.promotion != PIECE_TYPE_NB) {
        if (movingPiece != PAWN ||
            (move.promotion != QUEEN &&
             move.promotion != ROOK &&
             move.promotion != BISHOP &&
             move.promotion != KNIGHT) ||
            rankOf(move.to) != ((color == WHITE) ? 7 : 0)) {
            return false;
        }
    }

    // Remove captured piece
    if (capturedPiece != -1) {
        board.pieces[enemy][capturedPiece] &=
            ~bit(capturedSquare);
    }

    // Move piece
    board.pieces[color][movingPiece] &= ~fromBit;

    if (move.promotion != PIECE_TYPE_NB) {
        board.pieces[color][move.promotion] |= toBit;
    } else {
        board.pieces[color][movingPiece] |= toBit;
    }

    // Update en passant target
    board.enPassantSquare = -1;

    if (movingPiece == PAWN &&
        std::abs(move.to - move.from) == 16) {
        board.enPassantSquare =
            (move.from + move.to) / 2;
    }

    return true;
}

// KING CHECK DETECTION
bool isKingInCheck(
    const Board& board,
    Color color
) {
    Bitboard king = board.pieces[color][KING];

    if (king == 0 || (king & (king - 1)) != 0) {
        return false;
    }

    int kingSquare = __builtin_ctzll(king);

    Color enemy = (color == WHITE) ? BLACK : WHITE;

    return isSquareAttacked(
        board,
        kingSquare,
        enemy
    );
}

// CHECKMATE DETECTION
bool isCheckmate(
    const Board& board,
    Color color
) {
    if (!isKingInCheck(board, color)) {
        return false;
    }

    return generateLegalMoves(board, color).empty();
}

// STALEMATE DETECTION
bool isStalemate(
    const Board& board,
    Color color
) {
    if (isKingInCheck(board, color)) {
        return false;
    }

    return generateLegalMoves(board, color).empty();
}

}

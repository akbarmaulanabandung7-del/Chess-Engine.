
#include "search.h"

namespace ACE {

int evaluatePosition(const Board& board) {
    const int pieceValues[PIECE_TYPE_NB] = {
        100,   // Pawn
        320,   // Knight
        330,   // Bishop
        500,   // Rook
        900,   // Queen
        20000  // King
    };

    int score = 0;

    for (int color = 0; color < COLOR_NB; ++color) {
        int sign = (color == WHITE) ? 1 : -1;

        for (int piece = 0; piece < PIECE_TYPE_NB; ++piece) {
            Bitboard pieces = board.pieces[color][piece];

            while (pieces) {
                score += sign * pieceValues[piece];
                pieces &= pieces - 1;
            }
        }
    }

    return board.sideToMove == WHITE ? score : -score;
}

}

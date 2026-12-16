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

}

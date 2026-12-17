
#include <iostream>
#include "board.h"

using namespace ACE;

int main() {
    Board board{};

    // Test 1: White king is in check by black rook
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[BLACK][ROOK] = bit(E8);

    if (!isKingInCheck(board, WHITE)) return 1;

    // Test 2: White king is not in check
    board.pieces[BLACK][ROOK] = bit(A8);

    if (isKingInCheck(board, WHITE)) return 2;

    // Test 3: Black king is in check by white bishop
    board = Board{};
    board.pieces[BLACK][KING] = bit(E8);
    board.pieces[WHITE][BISHOP] = bit(B5);

    if (!isKingInCheck(board, BLACK)) return 3;

    // Test 4: White king is in check by black knight
    board = Board{};
    board.pieces[WHITE][KING] = bit(D4);
    board.pieces[BLACK][KNIGHT] = bit(E6);

    if (!isKingInCheck(board, WHITE)) return 4;

    // Test 5: White king is in check by black pawn
    board = Board{};
    board.pieces[WHITE][KING] = bit(E4);
    board.pieces[BLACK][PAWN] = bit(D5);

    if (!isKingInCheck(board, WHITE)) return 5;

    // Test 6: King is not in check when attack is blocked
    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[BLACK][ROOK] = bit(E8);
    board.pieces[WHITE][PAWN] = bit(E4);

    if (isKingInCheck(board, WHITE)) return 6;

    // Test 7: Invalid position without a king
    board = Board{};

    if (isKingInCheck(board, WHITE)) return 7;

    std::cout << "All king check tests passed!\n";

    return 0;
}

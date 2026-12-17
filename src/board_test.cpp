
#include <iostream>
#include "board.h"

using namespace ACE;

int main() {
    Board board{};

    // Test 1: White pawn
    board.pieces[WHITE][PAWN] = bit(D4);

    if (!isSquareAttacked(board, C5, WHITE)) return 1;
    if (!isSquareAttacked(board, E5, WHITE)) return 2;
    if (isSquareAttacked(board, D5, WHITE)) return 3;

    // Test 2: Black pawn
    board = Board{};
    board.pieces[BLACK][PAWN] = bit(D5);

    if (!isSquareAttacked(board, C4, BLACK)) return 4;
    if (!isSquareAttacked(board, E4, BLACK)) return 5;

    // Test 3: Knight
    board = Board{};
    board.pieces[WHITE][KNIGHT] = bit(D4);

    if (!isSquareAttacked(board, E6, WHITE)) return 6;
    if (isSquareAttacked(board, E5, WHITE)) return 7;

    // Test 4: Bishop
    board = Board{};
    board.pieces[WHITE][BISHOP] = bit(D4);

    if (!isSquareAttacked(board, G7, WHITE)) return 8;

    // Test 5: Bishop blocked
    board.pieces[BLACK][PAWN] = bit(F6);

    if (isSquareAttacked(board, G7, WHITE)) return 9;

    // Test 6: Rook
    board = Board{};
    board.pieces[WHITE][ROOK] = bit(D4);

    if (!isSquareAttacked(board, D8, WHITE)) return 10;

    // Test 7: Rook blocked
    board.pieces[BLACK][PAWN] = bit(D6);

    if (isSquareAttacked(board, D8, WHITE)) return 11;

    // Test 8: Queen
    board = Board{};
    board.pieces[WHITE][QUEEN] = bit(D4);

    if (!isSquareAttacked(board, D8, WHITE)) return 12;
    if (!isSquareAttacked(board, G7, WHITE)) return 13;

    // Test 9: King
    board = Board{};
    board.pieces[WHITE][KING] = bit(D4);

    if (!isSquareAttacked(board, E5, WHITE)) return 14;
    if (isSquareAttacked(board, F6, WHITE)) return 15;

    // Test 10: Invalid square
    if (isSquareAttacked(board, -1, WHITE)) return 16;
    if (isSquareAttacked(board, 64, WHITE)) return 17;

    std::cout << "All attack detection tests passed!\n";

    return 0;
}

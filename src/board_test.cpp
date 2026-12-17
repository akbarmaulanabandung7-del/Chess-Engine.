
#include "board.h"
#include <iostream>

using namespace ACE;

bool testCheckmate() {
    Board board{};

    board.pieces[WHITE][KING] = bit(A1);
    board.pieces[BLACK][QUEEN] = bit(B2);
    board.pieces[BLACK][KING] = bit(C3);

    return isCheckmate(board, WHITE);
}

bool testStalemate() {
    Board board{};

    board.pieces[WHITE][KING] = bit(A1);
    board.pieces[BLACK][KING] = bit(C2);
    board.pieces[BLACK][QUEEN] = bit(B3);

    return isStalemate(board, WHITE);
}

bool testNotCheckmate() {
    Board board{};

    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[WHITE][ROOK] = bit(A1);
    board.pieces[BLACK][KING] = bit(H8);
    board.pieces[BLACK][ROOK] = bit(E8);

    return !isCheckmate(board, WHITE);
}

bool testNotStalemate() {
    Board board{};
    initializeBoard(board);

    return !isStalemate(board, WHITE);
}

int main() {
    int passed = 0;
    int total = 4;

    if (testCheckmate()) {
        std::cout << "[PASS] Checkmate detection\n";
        passed++;
    } else {
        std::cout << "[FAIL] Checkmate detection\n";
    }

    if (testStalemate()) {
        std::cout << "[PASS] Stalemate detection\n";
        passed++;
    } else {
        std::cout << "[FAIL] Stalemate detection\n";
    }

    if (testNotCheckmate()) {
        std::cout << "[PASS] Non-checkmate position\n";
        passed++;
    } else {
        std::cout << "[FAIL] Non-checkmate position\n";
    }

    if (testNotStalemate()) {
        std::cout << "[PASS] Non-stalemate position\n";
        passed++;
    } else {
        std::cout << "[FAIL] Non-stalemate position\n";
    }

    std::cout << "\nResult: "
              << passed << "/" << total
              << " tests passed.\n";

    return passed == total ? 0 : 1;
}

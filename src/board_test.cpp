
#include "board.h"
#include <iostream>
#include <vector>

using namespace ACE;

bool containsMove(
    const std::vector<Move>& moves,
    int from,
    int to
) {
    for (const Move& move : moves) {
        if (move.from == from && move.to == to) {
            return true;
        }
    }

    return false;
}

bool testCannotCaptureEnemyKing() {
    Board board{};

    board.pieces[WHITE][KING] = bit(A1);
    board.pieces[WHITE][ROOK] = bit(A2);

    board.pieces[BLACK][KING] = bit(A7);

    std::vector<Move> moves =
        generateLegalMoves(board, WHITE);

    return !containsMove(moves, A2, A7);
}

bool testNormalMoveStillWorks() {
    Board board{};

    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[WHITE][ROOK] = bit(A1);

    board.pieces[BLACK][KING] = bit(H8);

    std::vector<Move> moves =
        generateLegalMoves(board, WHITE);

    return containsMove(moves, A1, A2);
}

bool testKingCannotCaptureEnemyKing() {
    Board board{};

    board.pieces[WHITE][KING] = bit(E4);
    board.pieces[BLACK][KING] = bit(E5);

    std::vector<Move> moves =
        generateLegalMoves(board, WHITE);

    return !containsMove(moves, E4, E5);
}

int main() {
    int passed = 0;
    const int total = 3;

    if (testCannotCaptureEnemyKing()) {
        std::cout << "[PASS] Rook cannot capture enemy king\n";
        passed++;
    } else {
        std::cout << "[FAIL] Rook cannot capture enemy king\n";
    }

    if (testNormalMoveStillWorks()) {
        std::cout << "[PASS] Normal legal move still works\n";
        passed++;
    } else {
        std::cout << "[FAIL] Normal legal move still works\n";
    }

    if (testKingCannotCaptureEnemyKing()) {
        std::cout << "[PASS] King cannot capture enemy king\n";
        passed++;
    } else {
        std::cout << "[FAIL] King cannot capture enemy king\n";
    }

    std::cout << "\nResult: "
              << passed << "/" << total
              << " tests passed.\n";

    return passed == total ? 0 : 1;
}

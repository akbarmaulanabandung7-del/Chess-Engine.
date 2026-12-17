
#include <iostream>
#include "board.h"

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

int main() {
    Board board{};

    // TEST 1: Initial position must have 20 legal moves
    initializeBoard(board);

    auto moves = generateLegalMoves(board, WHITE);

    if (moves.size() != 20) {
        std::cout << "Test 1 failed: "
                  << moves.size() << " moves\n";
        return 1;
    }

    // TEST 2: King cannot move onto an attacked square
    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[BLACK][ROOK] = bit(E8);

    moves = generateLegalMoves(board, WHITE);

    if (containsMove(moves, E1, E2)) {
        std::cout << "Test 2 failed\n";
        return 2;
    }

    // TEST 3: A pinned rook cannot expose its king
    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[WHITE][ROOK] = bit(E2);
    board.pieces[BLACK][ROOK] = bit(E8);

    moves = generateLegalMoves(board, WHITE);

    if (containsMove(moves, E2, D2)) {
        std::cout << "Test 3 failed\n";
        return 3;
    }

    // TEST 4: King must escape check
    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[BLACK][ROOK] = bit(E8);
    board.pieces[WHITE][ROOK] = bit(A1);

    moves = generateLegalMoves(board, WHITE);

    if (moves.empty()) {
        std::cout << "Test 4 failed\n";
        return 4;
    }

    std::cout << "All legal move tests passed!\n";

    return 0;
}

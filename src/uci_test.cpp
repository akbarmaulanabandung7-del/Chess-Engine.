
#include <iostream>
#include <string>
#include "board.h"

using namespace ACE;

int passed = 0;
int failed = 0;

void test(const std::string& name, bool result) {
    if (result) {
        std::cout << "[PASS] " << name << "\n";
        ++passed;
    } else {
        std::cout << "[FAIL] " << name << "\n";
        ++failed;
    }
}

int main() {
    Board board;

    initializeBoard(board);

    test(
        "Starting position has 20 legal moves",
        generateLegalMoves(board, WHITE).size() == 20
    );

    test(
        "e2-e4 is a legal move",
        [&]() {
            for (const Move& move : generateLegalMoves(board, WHITE)) {
                if (move.from == E2 && move.to == E4)
                    return true;
            }
            return false;
        }()
    );

    Move e2e4 = {E2, E4};
    bool moved = makeMove(board, e2e4, WHITE);

    test("e2-e4 can be applied", moved);
    test("Black moves after e2-e4", board.sideToMove == BLACK);

    test(
        "e7-e5 is legal after e2-e4",
        [&]() {
            for (const Move& move : generateLegalMoves(board, BLACK)) {
                if (move.from == E7 && move.to == E5)
                    return true;
            }
            return false;
        }()
    );

    std::cout << "\n----------------------\n";
    std::cout << "Passed: " << passed << "\n";
    std::cout << "Failed: " << failed << "\n";

    return failed == 0 ? 0 : 1;
}

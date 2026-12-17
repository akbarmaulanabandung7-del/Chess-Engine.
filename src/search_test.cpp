
#include <iostream>
#include "search.h"

using namespace ACE;

int passed = 0;
int failed = 0;

void test(const char* name, bool result) {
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
        "Starting position evaluation is zero",
        evaluatePosition(board) == 0
    );

    test(
        "Starting position has 20 legal moves",
        generateLegalMoves(board, WHITE).size() == 20
    );

    unsigned long long nodes = 0;

    int score = negamax(
        board,
        1,
        -1000000,
        1000000,
        nodes
    );

    test(
        "Negamax searches starting position",
        nodes > 0
    );

    test(
        "Negamax returns a valid score",
        score > -1000000 && score < 1000000
    );

    SearchResult result = findBestMove(board, 2);

    test(
        "Search returns a valid move",
        result.bestMove.from >= 0 &&
        result.bestMove.from < 64 &&
        result.bestMove.to >= 0 &&
        result.bestMove.to < 64
    );

    test(
        "Search reports correct depth",
        result.depth == 2
    );

    test(
        "Search counts visited nodes",
        result.nodes > 0
    );

    std::cout << "\n----------------------\n";
    std::cout << "Passed: " << passed << "\n";
    std::cout << "Failed: " << failed << "\n";

    return failed == 0 ? 0 : 1;
}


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

    // Piece-Square Table tests

    Board advancedPawn = board;

    advancedPawn.pieces[WHITE][PAWN] &= ~bit(A2);
    advancedPawn.pieces[WHITE][PAWN] |= bit(A4);

    test(
        "PST changes evaluation when pawn moves",
        evaluatePosition(advancedPawn) != evaluatePosition(board)
    );

    // King Endgame Evaluation test

    Board endgameEdge = board;

    for (int color = 0; color < COLOR_NB; ++color) {
        endgameEdge.pieces[color][KNIGHT] = 0;
        endgameEdge.pieces[color][BISHOP] = 0;
        endgameEdge.pieces[color][ROOK] = 0;
        endgameEdge.pieces[color][QUEEN] = 0;
    }

    endgameEdge.pieces[WHITE][KING] = bit(A1);

    Board endgameCenter = endgameEdge;
    endgameCenter.pieces[WHITE][KING] = bit(D4);

    test(
        "Endgame king prefers central square",
        evaluatePosition(endgameCenter) >
        evaluatePosition(endgameEdge)
    );

    test(
        "Starting position has 20 legal moves",
        generateLegalMoves(board, WHITE).size() == 20
    );

    unsigned long long nodes = 0;

    int score = negamax(
        board, 1, -1000000, 1000000, nodes
    );

    test("Negamax searches starting position", nodes > 0);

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

    test("Search reports correct depth", result.depth == 2);
    test("Search counts visited nodes", result.nodes > 0);

    // Transposition Table tests

    std::uint64_t originalKey = computePositionKey(board);

    Board changedTurn = board;
    changedTurn.sideToMove = BLACK;

    test(
        "Position key changes with side to move",
        computePositionKey(changedTurn) != originalKey
    );

    Board changedCastling = board;
    changedCastling.whiteKingSide = false;

    test(
        "Position key changes with castling rights",
        computePositionKey(changedCastling) != originalKey
    );

    Board changedEnPassant = board;
    changedEnPassant.enPassantSquare = 20;

    test(
        "Position key changes with en passant square",
        computePositionKey(changedEnPassant) != originalKey
    );

    // Quiescence Search tests

    unsigned long long qNodes = 0;

    int qScore = quiescenceSearch(
        board,
        -1000000,
        1000000,
        qNodes
    );

    test("Quiescence search visits nodes", qNodes > 0);

    test(
        "Quiescence search returns valid score",
        qScore > -1000000 && qScore < 1000000
    );

    unsigned long long qNodesAgain = 0;

    int qScoreAgain = quiescenceSearch(
        board,
        -1000000,
        1000000,
        qNodesAgain
    );

    test(
        "Quiescence search gives consistent score",
        qScore == qScoreAgain
    );

    std::cout << "\n----------------------\n";
    std::cout << "Passed: " << passed << "\n";
    std::cout << "Failed: " << failed << "\n";

    return failed == 0 ? 0 : 1;
}

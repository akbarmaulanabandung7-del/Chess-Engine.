
#include <iostream>
#include <vector>
#include <cstdint>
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

bool isLegalMove(const Board& board, const Move& bestMove) {
    std::vector<Move> legalMoves =
        generateLegalMoves(board, board.sideToMove);

    for (const Move& move : legalMoves) {
        if (
            move.from == bestMove.from &&
            move.to == bestMove.to &&
            move.promotion == bestMove.promotion
        ) {
            return true;
        }
    }

    return false;
}

bool isValidMove(const Move& move) {
    return
        move.from >= 0 && move.from < 64 &&
        move.to >= 0 && move.to < 64;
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

    // Pawn Structure Evaluation tests

    auto clearPawns = [](Board& position) {
        position.pieces[WHITE][PAWN] = 0;
        position.pieces[BLACK][PAWN] = 0;
    };

    Board doubledPawns = board;
    clearPawns(doubledPawns);
    doubledPawns.pieces[WHITE][PAWN] = bit(A2) | bit(A3);

    Board separatedPawns = board;
    clearPawns(separatedPawns);
    separatedPawns.pieces[WHITE][PAWN] = bit(A2) | bit(B3);

    test(
        "Doubled pawns receive a penalty",
        evaluatePosition(separatedPawns) >
        evaluatePosition(doubledPawns)
    );

    Board isolatedPawns = board;
    clearPawns(isolatedPawns);
    isolatedPawns.pieces[WHITE][PAWN] = bit(A2) | bit(C2);

    Board connectedPawns = board;
    clearPawns(connectedPawns);
    connectedPawns.pieces[WHITE][PAWN] = bit(A2) | bit(B2);

    test(
        "Isolated pawns receive a penalty",
        evaluatePosition(connectedPawns) >
        evaluatePosition(isolatedPawns)
    );

    Board blockedPassedPawn = board;
    clearPawns(blockedPassedPawn);
    blockedPassedPawn.pieces[WHITE][PAWN] = bit(A4);
    blockedPassedPawn.pieces[BLACK][PAWN] = bit(B6);

    Board freePassedPawn = board;
    clearPawns(freePassedPawn);
    freePassedPawn.pieces[WHITE][PAWN] = bit(A4);
    freePassedPawn.pieces[BLACK][PAWN] = bit(H6);

    test(
        "Passed pawns receive a bonus",
        evaluatePosition(freePassedPawn) >
        evaluatePosition(blockedPassedPawn)
    );

    // Bishop Pair Evaluation test

    Board bishopPair = board;
    bishopPair.pieces[WHITE][BISHOP] = bit(C1) | bit(F1);

    Board singleBishop = bishopPair;
    singleBishop.pieces[WHITE][BISHOP] = bit(C1);

    test(
        "Bishop pair receives a bonus",
        evaluatePosition(bishopPair) >
        evaluatePosition(singleBishop)
    );

    // Rook Open File Evaluation test

    Board rookOpenFile = board;
    rookOpenFile.pieces[WHITE][PAWN] &= ~bit(D2);
    rookOpenFile.pieces[WHITE][ROOK] = bit(D1);

    Board rookClosedFile = rookOpenFile;
    rookClosedFile.pieces[WHITE][ROOK] = bit(A1);

    test(
        "Rook prefers open file",
        evaluatePosition(rookOpenFile) >
        evaluatePosition(rookClosedFile)
    );

    // Move generation

    test(
        "Starting position has 20 legal moves",
        generateLegalMoves(board, WHITE).size() == 20
    );

    // Negamax tests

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
        isValidMove(result.bestMove)
    );

    test("Search reports correct depth", result.depth == 2);
    test("Search counts visited nodes", result.nodes > 0);

    test(
        "History heuristic search returns a legal move",
        isLegalMove(board, result.bestMove)
    );

    // Countermove Heuristic integration test

    SearchResult counterMoveResult = findBestMove(board, 3);

    test(
        "Countermove heuristic search returns a legal move",
        isLegalMove(board, counterMoveResult.bestMove)
    );

    test(
        "Countermove heuristic search visits nodes",
        counterMoveResult.nodes > 0
    );

    test(
        "Countermove heuristic search reaches depth 3",
        counterMoveResult.depth == 3
    );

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
        qNodes,
        0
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
        qNodesAgain,
        0
    );

    test(
        "Quiescence search gives consistent score",
        qScore == qScoreAgain
    );

    // Late Move Reduction integration tests

    SearchResult lmrResult = findBestMove(board, 4);

    test(
        "LMR search returns a valid move",
        isValidMove(lmrResult.bestMove)
    );

    test(
        "LMR search returns a legal move",
        isLegalMove(board, lmrResult.bestMove)
    );

    test(
        "LMR search visits nodes and reaches depth 4",
        lmrResult.nodes > 0 &&
        lmrResult.depth == 4
    );

    // Aspiration Windows integration tests

    SearchResult fullWindowResult = findBestMove(board, 4);

    SearchResult aspirationResult =
        iterativeDeepening(board, 4);

    test(
        "Aspiration search returns a valid move",
        isValidMove(aspirationResult.bestMove)
    );

    test(
        "Aspiration search returns a legal move",
        isLegalMove(board, aspirationResult.bestMove)
    );

    test(
        "Aspiration search reaches requested depth",
        aspirationResult.depth == 4
    );

    test(
        "Aspiration search visits nodes",
        aspirationResult.nodes > 0
    );

    test(
        "Aspiration search score matches full-window search",
        aspirationResult.score == fullWindowResult.score
    );

    std::cout << "\n----------------------\n";
    std::cout << "Passed: " << passed << "\n";
    std::cout << "Failed: " << failed << "\n";

    return failed == 0 ? 0 : 1;
}

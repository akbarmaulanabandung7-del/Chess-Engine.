
#include "board.h"
#include <iostream>

using namespace ACE;

int passed = 0;
int total = 0;

void check(const char* name, bool result) {
    total++;

    if (result) {
        passed++;
        std::cout << "[PASS] " << name << "\n";
    } else {
        std::cout << "[FAIL] " << name << "\n";
    }
}

bool sameBoard(const Board& a, const Board& b) {
    for (int c = 0; c < COLOR_NB; c++) {
        for (int p = 0; p < PIECE_TYPE_NB; p++) {
            if (a.pieces[c][p] != b.pieces[c][p]) {
                return false;
            }
        }
    }

    return a.enPassantSquare == b.enPassantSquare;
}

int main() {
    Board board{};
    Board original{};

    // 1. Pawn normal move
    initializeBoard(board);
    check("Pawn e2-e4", makeMove(board, {E2, E4}, WHITE));

    // 2. Pawn cannot jump over a piece
    initializeBoard(board);
    original = board;
    check(
        "Pawn cannot jump over piece",
        !makeMove(board, {E2, E5}, WHITE) &&
        sameBoard(board, original)
    );

    // 3. Knight movement
    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[BLACK][KING] = bit(E8);
    board.pieces[WHITE][KNIGHT] = bit(D4);

    check("Knight D4-E6", makeMove(board, {D4, E6}, WHITE));

    // 4. Knight invalid movement
    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[BLACK][KING] = bit(E8);
    board.pieces[WHITE][KNIGHT] = bit(D4);
    original = board;

    check(
        "Knight invalid move rejected",
        !makeMove(board, {D4, D5}, WHITE) &&
        sameBoard(board, original)
    );

    // 5. Bishop movement
    board = Board{};
    board.pieces[WHITE][KING] = bit(A1);
    board.pieces[BLACK][KING] = bit(H8);
    board.pieces[WHITE][BISHOP] = bit(D4);

    check("Bishop D4-H8", makeMove(board, {D4, H8}, WHITE));

    // 6. Rook movement
    board = Board{};
    board.pieces[WHITE][KING] = bit(A1);
    board.pieces[BLACK][KING] = bit(H8);
    board.pieces[WHITE][ROOK] = bit(A2);

    check("Rook A2-A6", makeMove(board, {A2, A6}, WHITE));

    // 7. Queen movement
    board = Board{};
    board.pieces[WHITE][KING] = bit(A1);
    board.pieces[BLACK][KING] = bit(H8);
    board.pieces[WHITE][QUEEN] = bit(D4);

    check("Queen D4-H8", makeMove(board, {D4, H8}, WHITE));

    // 8. King movement
    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[BLACK][KING] = bit(H8);

    check("King E1-E2", makeMove(board, {E1, E2}, WHITE));

    // 9. Piece cannot jump over another piece
    initializeBoard(board);
    original = board;

    check(
        "Rook cannot jump over pieces",
        !makeMove(board, {A1, A4}, WHITE) &&
        sameBoard(board, original)
    );

    // 10. King cannot move into check
    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[BLACK][KING] = bit(H8);
    board.pieces[BLACK][ROOK] = bit(E8);
    original = board;

    check(
        "King cannot move into check",
        !makeMove(board, {E1, E2}, WHITE) &&
        sameBoard(board, original)
    );

    // 11. Cannot capture enemy king
    board = Board{};
    board.pieces[WHITE][KING] = bit(A1);
    board.pieces[WHITE][ROOK] = bit(A2);
    board.pieces[BLACK][KING] = bit(A7);
    original = board;

    check(
        "Cannot capture enemy king",
        !makeMove(board, {A2, A7}, WHITE) &&
        sameBoard(board, original)
    );

    // 12. Invalid move must not change board
    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[BLACK][KING] = bit(H8);
    board.pieces[WHITE][ROOK] = bit(A1);
    original = board;

    check(
        "Invalid move preserves board",
        !makeMove(board, {A1, B3}, WHITE) &&
        sameBoard(board, original)
    );

    std::cout << "\n========================\n";
    std::cout << "RESULT: " << passed
              << "/" << total << " PASSED\n";
    std::cout << "========================\n";

    return passed == total ? 0 : 1;
}

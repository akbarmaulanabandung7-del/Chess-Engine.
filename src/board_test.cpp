
#include "board.h"
#include <iostream>
#include <vector>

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

bool hasMove(const std::vector<Move>& moves, int from, int to) {
    for (const Move& move : moves) {
        if (move.from == from && move.to == to)
            return true;
    }
    return false;
}

int main() {
    Board board{};

    // 1-23. Existing regression tests

    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[BLACK][KING] = bit(H8);
    board.pieces[WHITE][PAWN] = bit(A7);
    check("Pawn promotion to queen",
        makeMove(board, {A7, A8, QUEEN}, WHITE) &&
        (board.pieces[WHITE][QUEEN] & bit(A8)) &&
        !(board.pieces[WHITE][PAWN] & bit(A8)));

    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[BLACK][KING] = bit(H8);
    board.pieces[WHITE][PAWN] = bit(B7);
    check("Pawn promotion to rook",
        makeMove(board, {B7, B8, ROOK}, WHITE) &&
        (board.pieces[WHITE][ROOK] & bit(B8)));

    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[BLACK][KING] = bit(H8);
    board.pieces[WHITE][PAWN] = bit(C7);
    check("Pawn promotion to bishop",
        makeMove(board, {C7, C8, BISHOP}, WHITE) &&
        (board.pieces[WHITE][BISHOP] & bit(C8)));

    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[BLACK][KING] = bit(H8);
    board.pieces[WHITE][PAWN] = bit(D7);
    check("Pawn promotion to knight",
        makeMove(board, {D7, D8, KNIGHT}, WHITE) &&
        (board.pieces[WHITE][KNIGHT] & bit(D8)));

    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[BLACK][KING] = bit(H8);
    board.pieces[WHITE][PAWN] = bit(A7);
    check("Promotion choice required",
        !makeMove(board, {A7, A8}, WHITE));

    board = Board{};
    board.pieces[WHITE][KING] = bit(A1);
    board.pieces[BLACK][KING] = bit(H8);
    board.pieces[WHITE][PAWN] = bit(E5);
    board.pieces[BLACK][PAWN] = bit(D5);
    board.enPassantSquare = D6;
    check("En passant capture",
        makeMove(board, {E5, D6, PIECE_TYPE_NB, true}, WHITE) &&
        (board.pieces[WHITE][PAWN] & bit(D6)) &&
        !(board.pieces[BLACK][PAWN] & bit(D5)));

    board = Board{};
    board.pieces[WHITE][KING] = bit(A1);
    board.pieces[BLACK][KING] = bit(H8);
    board.pieces[WHITE][PAWN] = bit(E5);
    board.pieces[BLACK][PAWN] = bit(D5);
    board.enPassantSquare = C6;
    check("Invalid en passant target rejected",
        !makeMove(board, {E5, D6, PIECE_TYPE_NB, true}, WHITE));

    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[BLACK][KING] = bit(E8);
    board.pieces[WHITE][ROOK] = bit(A1);
    std::vector<Move> moves = generateLegalMoves(board, WHITE);
    check("Legal rook move generated", hasMove(moves, A1, A2));

    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[WHITE][ROOK] = bit(E2);
    board.pieces[BLACK][KING] = bit(H8);
    board.pieces[BLACK][ROOK] = bit(E8);
    moves = generateLegalMoves(board, WHITE);
    check("Pinned rook cannot expose king", !hasMove(moves, E2, F2));

    board = Board{};
    board.pieces[WHITE][KING] = bit(A1);
    board.pieces[BLACK][KING] = bit(A2);
    moves = generateLegalMoves(board, WHITE);
    check("King cannot capture enemy king", !hasMove(moves, A1, A2));

    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[WHITE][ROOK] = bit(H1);
    board.pieces[BLACK][KING] = bit(A8);
    check("White kingside castling",
        makeMove(board, {E1, G1, PIECE_TYPE_NB, false, true}, WHITE) &&
        (board.pieces[WHITE][KING] & bit(G1)) &&
        (board.pieces[WHITE][ROOK] & bit(F1)));

    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[WHITE][ROOK] = bit(A1);
    board.pieces[BLACK][KING] = bit(H8);
    check("White queenside castling",
        makeMove(board, {E1, C1, PIECE_TYPE_NB, false, true}, WHITE) &&
        (board.pieces[WHITE][KING] & bit(C1)) &&
        (board.pieces[WHITE][ROOK] & bit(D1)));

    board = Board{};
    board.pieces[BLACK][KING] = bit(E8);
    board.pieces[BLACK][ROOK] = bit(H8);
    board.pieces[WHITE][KING] = bit(A1);
    check("Black kingside castling",
        makeMove(board, {E8, G8, PIECE_TYPE_NB, false, true}, BLACK) &&
        (board.pieces[BLACK][KING] & bit(G8)) &&
        (board.pieces[BLACK][ROOK] & bit(F8)));

    board = Board{};
    board.pieces[BLACK][KING] = bit(E8);
    board.pieces[BLACK][ROOK] = bit(A8);
    board.pieces[WHITE][KING] = bit(H1);
    check("Black queenside castling",
        makeMove(board, {E8, C8, PIECE_TYPE_NB, false, true}, BLACK) &&
        (board.pieces[BLACK][KING] & bit(C8)) &&
        (board.pieces[BLACK][ROOK] & bit(D8)));

    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[WHITE][ROOK] = bit(H1);
    board.pieces[WHITE][BISHOP] = bit(F1);
    board.pieces[BLACK][KING] = bit(A8);
    check("Castling blocked by piece",
        !makeMove(board, {E1, G1, PIECE_TYPE_NB, false, true}, WHITE));

    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[WHITE][ROOK] = bit(H1);
    board.pieces[BLACK][KING] = bit(A8);
    board.pieces[BLACK][ROOK] = bit(E8);
    check("Cannot castle while in check",
        !makeMove(board, {E1, G1, PIECE_TYPE_NB, false, true}, WHITE));

    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[WHITE][ROOK] = bit(H1);
    board.pieces[BLACK][KING] = bit(A8);
    board.pieces[BLACK][ROOK] = bit(F8);
    check("Cannot castle through attacked square",
        !makeMove(board, {E1, G1, PIECE_TYPE_NB, false, true}, WHITE));

    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[WHITE][ROOK] = bit(H1);
    board.pieces[BLACK][KING] = bit(A8);
    board.whiteKingSide = false;
    check("Cannot castle without rights",
        !makeMove(board, {E1, G1, PIECE_TYPE_NB, false, true}, WHITE));

    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[BLACK][KING] = bit(A8);
    check("Cannot castle without rook",
        !makeMove(board, {E1, G1, PIECE_TYPE_NB, false, true}, WHITE));

    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[WHITE][ROOK] = bit(H1);
    board.pieces[BLACK][KING] = bit(A8);
    bool kingMoved = makeMove(board, {E1, E2}, WHITE) &&
                     makeMove(board, {E2, E1}, WHITE);
    check("King move permanently removes castling rights",
        kingMoved && !board.whiteKingSide && !board.whiteQueenSide);

    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[WHITE][ROOK] = bit(H1);
    board.pieces[BLACK][KING] = bit(A8);
    bool rookMoved = makeMove(board, {H1, H2}, WHITE) &&
                     makeMove(board, {H2, H1}, WHITE);
    check("Rook move removes kingside castling right",
        rookMoved && !board.whiteKingSide && board.whiteQueenSide);

    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[WHITE][ROOK] = bit(H1);
    board.pieces[BLACK][KING] = bit(A8);
    board.pieces[BLACK][ROOK] = bit(H8);
    check("Capturing rook removes castling right",
        makeMove(board, {H8, H1}, BLACK) && !board.whiteKingSide);

    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[WHITE][ROOK] = bit(H1);
    board.pieces[BLACK][KING] = bit(A8);
    moves = generateLegalMoves(board, WHITE);
    check("Castling generated as legal move", hasMove(moves, E1, G1));

    // 24. FEN: starting position
    const std::string startFEN =
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

    board = Board{};
    bool loaded = loadFEN(board, startFEN);
    check("FEN starting position load and generate",
        loaded && generateFEN(board, WHITE) == startFEN);

    // 25. FEN: black to move and no castling rights
    const std::string blackFEN =
        "4k3/8/8/8/8/8/8/4K3 b - - 7 12";

    board = Board{};
    loaded = loadFEN(board, blackFEN);
    check("FEN black turn and no castling rights",
        loaded &&
        board.sideToMove == BLACK &&
        !board.whiteKingSide &&
        !board.whiteQueenSide &&
        !board.blackKingSide &&
        !board.blackQueenSide &&
        generateFEN(board, BLACK) == blackFEN);

    // 26. FEN: en passant
    const std::string epFEN =
        "4k3/8/8/3pP3/8/8/8/4K3 w - d6 0 1";

    board = Board{};
    loaded = loadFEN(board, epFEN);
    check("FEN en passant square",
        loaded &&
        board.enPassantSquare == D6 &&
        generateFEN(board, WHITE) == epFEN);

    // 27. FEN: move counters
    const std::string counterFEN =
        "4k3/8/8/8/8/8/8/4K3 w - - 23 42";

    board = Board{};
    loaded = loadFEN(board, counterFEN);
    check("FEN halfmove and fullmove counters",
        loaded &&
        board.halfmoveClock == 23 &&
        board.fullmoveNumber == 42 &&
        generateFEN(board, WHITE) == counterFEN);

    // 28. Invalid FEN rejected without changing board
    board = Board{};
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[BLACK][KING] = bit(E8);
    const std::string before = generateFEN(board, WHITE);

    const bool invalidRejected =
        !loadFEN(board, "invalid fen");

    check("Invalid FEN rejected without changing board",
        invalidRejected &&
        generateFEN(board, WHITE) == before);

    std::cout << "\n========================\n";
    std::cout << "RESULT: " << passed << "/" << total << " PASSED\n";
    std::cout << "========================\n";

    return passed == total ? 0 : 1;
}

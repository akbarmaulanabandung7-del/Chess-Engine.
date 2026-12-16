
#include <iostream>
#include "board.h"

bool testWhiteEnPassant() {
    ACE::Board board{};

    board.pieces[ACE::WHITE][ACE::PAWN] =
        ACE::bit(ACE::E5);

    board.pieces[ACE::BLACK][ACE::PAWN] =
        ACE::bit(ACE::D5);

    board.enPassantSquare = ACE::D6;

    auto moves = ACE::generatePawnMoves(
        board, ACE::WHITE
    );

    for (const auto& move : moves) {
        if (move.from == ACE::E5 &&
            move.to == ACE::D6 &&
            move.enPassant) {
            return true;
        }
    }

    return false;
}

bool testBlackEnPassant() {
    ACE::Board board{};

    board.pieces[ACE::BLACK][ACE::PAWN] =
        ACE::bit(ACE::E4);

    board.pieces[ACE::WHITE][ACE::PAWN] =
        ACE::bit(ACE::D4);

    board.enPassantSquare = ACE::D3;

    auto moves = ACE::generatePawnMoves(
        board, ACE::BLACK
    );

    for (const auto& move : moves) {
        if (move.from == ACE::E4 &&
            move.to == ACE::D3 &&
            move.enPassant) {
            return true;
        }
    }

    return false;
}

int main() {
    std::cout << "=== ACE EN PASSANT TEST ===\n";

    bool white = testWhiteEnPassant();
    bool black = testBlackEnPassant();

    std::cout << "White En Passant: "
              << (white ? "PASS" : "FAIL") << "\n";

    std::cout << "Black En Passant: "
              << (black ? "PASS" : "FAIL") << "\n";

    if (white && black) {
        std::cout << "EN PASSANT TEST PASSED!\n";
        return 0;
    }

    std::cerr << "EN PASSANT TEST FAILED!\n";
    return 1;
}

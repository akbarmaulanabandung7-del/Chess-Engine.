#include <iostream>
#include "board.h"

int main() {
    ACE::Board board{};

    // Pion putih di e5
    board.pieces[ACE::WHITE][ACE::PAWN] =
        ACE::bit(ACE::E5);

    // Pion hitam baru saja bergerak ke d5
    board.pieces[ACE::BLACK][ACE::PAWN] =
        ACE::bit(ACE::D5);

    // Target En Passant adalah d6
    board.enPassantSquare = ACE::D6;

    auto moves = ACE::generatePawnMoves(
        board, ACE::WHITE
    );

    bool found = false;

    std::cout << "=== ACE EN PASSANT TEST ===\n";

    for (const auto& move : moves) {
        if (move.from == ACE::E5 &&
            move.to == ACE::D6 &&
            move.enPassant) {

            found = true;
            std::cout << "En Passant detected!\n";
        }
    }

    if (found) {
        std::cout << "EN PASSANT TEST PASSED!\n";
        return 0;
    }

    std::cerr << "EN PASSANT TEST FAILED!\n";
    return 1;
}

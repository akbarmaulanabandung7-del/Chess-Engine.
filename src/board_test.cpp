#include <iostream>
#include "board.h"

int main() {
    ACE::Board board{};

    // Posisi pengujian
    board.pieces[ACE::WHITE][ACE::PAWN] = ACE::bit(ACE::E4);
    board.pieces[ACE::BLACK][ACE::PAWN] = ACE::bit(ACE::D5) | ACE::bit(ACE::F5);

    auto moves = ACE::generatePawnMoves(board, ACE::WHITE);

    std::cout << "=== ACE PAWN CAPTURE TEST ===\n";

    for (const auto& move : moves) {
        std::cout << move.from << " -> " << move.to << "\n";
    }

    bool leftCapture = false;
    bool rightCapture = false;

    for (const auto& move : moves) {
        if (move.from == ACE::E4 && move.to == ACE::D5)
            leftCapture = true;

        if (move.from == ACE::E4 && move.to == ACE::F5)
            rightCapture = true;
    }

    if (leftCapture && rightCapture) {
        std::cout << "DIAGONAL CAPTURE TEST PASSED!\n";
        return 0;
    }

    std::cerr << "DIAGONAL CAPTURE TEST FAILED!\n";
    return 1;
}

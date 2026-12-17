
#include <iostream>
#include "board.h"

int main() {
    ACE::Board board{};

    // Kuda putih di D4
    board.pieces[ACE::WHITE][ACE::KNIGHT] =
        ACE::bit(ACE::D4);

    // Bidak putih sendiri di E6
    board.pieces[ACE::WHITE][ACE::PAWN] =
        ACE::bit(ACE::E6);

    // Bidak hitam di C6
    board.pieces[ACE::BLACK][ACE::PAWN] =
        ACE::bit(ACE::C6);

    auto moves = ACE::generateKnightMoves(
        board, ACE::WHITE
    );

    bool ownSquareBlocked = true;
    bool enemyCaptureAllowed = false;

    for (const auto& move : moves) {
        if (move.to == ACE::E6) {
            ownSquareBlocked = false;
        }

        if (move.to == ACE::C6) {
            enemyCaptureAllowed = true;
        }
    }

    std::cout << "=== ACE KNIGHT CAPTURE TEST ===\n";

    std::cout << "Own piece blocked: "
              << (ownSquareBlocked ? "PASS" : "FAIL")
              << "\n";

    std::cout << "Enemy capture allowed: "
              << (enemyCaptureAllowed ? "PASS" : "FAIL")
              << "\n";

    if (ownSquareBlocked && enemyCaptureAllowed) {
        std::cout << "KNIGHT CAPTURE TEST PASSED!\n";
        return 0;
    }

    std::cerr << "KNIGHT CAPTURE TEST FAILED!\n";
    return 1;
}

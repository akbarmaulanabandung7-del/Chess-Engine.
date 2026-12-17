
#include <iostream>
#include "board.h"

int main() {
    ACE::Board board{};

    // Kuda putih di tengah papan: D4
    board.pieces[ACE::WHITE][ACE::KNIGHT] =
        ACE::bit(ACE::D4);

    auto moves = ACE::generateKnightMoves(
        board, ACE::WHITE
    );

    std::cout << "=== ACE KNIGHT MOVE TEST ===\n";
    std::cout << "Knight position: D4\n";
    std::cout << "Generated moves: "
              << moves.size() << "\n";

    if (moves.size() != 8) {
        std::cerr << "KNIGHT MOVE TEST FAILED!\n";
        return 1;
    }

    std::cout << "KNIGHT MOVE TEST PASSED!\n";
    return 0;
}

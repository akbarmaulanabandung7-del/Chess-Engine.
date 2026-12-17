
#include <iostream>
#include "board.h"

int main() {
    ACE::Board board{};

    // Queen putih di D4
    board.pieces[ACE::WHITE][ACE::QUEEN] =
        ACE::bit(ACE::D4);

    auto moves = ACE::generateQueenMoves(
        board, ACE::WHITE
    );

    std::cout << "=== ACE QUEEN MOVE TEST ===\n";
    std::cout << "Queen position: D4\n";
    std::cout << "Generated moves: "
              << moves.size() << "\n";

    // Queen di D4 memiliki 27 langkah
    if (moves.size() != 27) {
        std::cerr << "QUEEN MOVE TEST FAILED!\n";
        return 1;
    }

    std::cout << "QUEEN MOVE TEST PASSED!\n";
    return 0;
}

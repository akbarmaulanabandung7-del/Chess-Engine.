
#include <iostream>
#include "board.h"

int main() {
    ACE::Board board{};

    // King putih di D4
    board.pieces[ACE::WHITE][ACE::KING] =
        ACE::bit(ACE::D4);

    auto moves = ACE::generateKingMoves(
        board, ACE::WHITE
    );

    std::cout << "=== ACE KING MOVE TEST ===\n";
    std::cout << "King position: D4\n";
    std::cout << "Generated moves: "
              << moves.size() << "\n";

    // King di D4 memiliki 8 langkah
    if (moves.size() != 8) {
        std::cerr << "KING MOVE TEST FAILED!\n";
        return 1;
    }

    std::cout << "KING MOVE TEST PASSED!\n";
    return 0;
}

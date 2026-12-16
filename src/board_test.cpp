#include <iostream>
#include "board.h"

int main() {
    ACE::Board board;
    ACE::initializeBoard(board);

    std::cout << "=== AKBAR CHESS ENGINE ===\n";
    std::cout << "Board initialized!\n";

    std::cout << "White pieces: "
              << __builtin_popcountll(board.occupied(ACE::WHITE))
              << "\n";

    std::cout << "Black pieces: "
              << __builtin_popcountll(board.occupied(ACE::BLACK))
              << "\n";

    std::cout << "Total pieces: "
              << __builtin_popcountll(board.allOccupied())
              << "\n";

    return 0;
}

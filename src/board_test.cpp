
#include <iostream>
#include "board.h"

int main() {
    ACE::Board board{};

    // Rook putih di D4
    board.pieces[ACE::WHITE][ACE::ROOK] =
        ACE::bit(ACE::D4);

    auto moves = ACE::generateRookMoves(
        board, ACE::WHITE
    );

    std::cout << "=== ACE ROOK MOVE TEST ===\n";
    std::cout << "Rook position: D4\n";
    std::cout << "Generated moves: "
              << moves.size() << "\n";

    // Rook di D4 memiliki 14 langkah
    if (moves.size() != 14) {
        std::cerr << "ROOK MOVE TEST FAILED!\n";
        return 1;
    }

    std::cout << "ROOK MOVE TEST PASSED!\n";
    return 0;
}

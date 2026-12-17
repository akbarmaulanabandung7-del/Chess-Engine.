
#include <iostream>
#include "board.h"

int main() {
    ACE::Board board{};

    // Bishop putih di D4
    board.pieces[ACE::WHITE][ACE::BISHOP] =
        ACE::bit(ACE::D4);

    auto moves = ACE::generateBishopMoves(
        board, ACE::WHITE
    );

    std::cout << "=== ACE BISHOP MOVE TEST ===\n";
    std::cout << "Bishop position: D4\n";
    std::cout << "Generated moves: "
              << moves.size() << "\n";

    // Bishop di D4 memiliki 13 langkah
    if (moves.size() != 13) {
        std::cerr << "BISHOP MOVE TEST FAILED!\n";
        return 1;
    }

    std::cout << "BISHOP MOVE TEST PASSED!\n";
    return 0;
}

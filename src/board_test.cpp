#include <iostream>
#include "board.h"

int main() {
    ACE::Board board;
    ACE::initializeBoard(board);

    auto whiteMoves = ACE::generatePawnMoves(board, ACE::WHITE);
    auto blackMoves = ACE::generatePawnMoves(board, ACE::BLACK);

    std::cout << "=== ACE PAWN MOVE TEST ===\n";

    std::cout << "White pawn moves: "
              << whiteMoves.size() << "\n";

    std::cout << "Black pawn moves: "
              << blackMoves.size() << "\n";

    std::cout << "Total pawn moves: "
              << whiteMoves.size() + blackMoves.size() << "\n";

    if (whiteMoves.size() != 16 ||
        blackMoves.size() != 16) {
        std::cerr << "PAWN TEST FAILED!\n";
        return 1;
    }

    std::cout << "PAWN TEST PASSED!\n";

    return 0;
}

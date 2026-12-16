#include <iostream>
#include "board.h"

int main() {

    ACE::Board board;
    ACE::initializeBoard(board);

    std::cout << "=== AKBAR CHESS ENGINE ===\n";

    ACE::printBoard(board);

    auto whiteMoves = ACE::generatePawnMoves(
        board, ACE::WHITE
    );

    auto blackMoves = ACE::generatePawnMoves(
        board, ACE::BLACK
    );

    std::cout << "White pawn moves: "
              << whiteMoves.size() << "\n";

    std::cout << "Black pawn moves: "
              << blackMoves.size() << "\n";

    std::cout << "Total pawn moves: "
              << whiteMoves.size() + blackMoves.size()
              << "\n";

    return 0;
}

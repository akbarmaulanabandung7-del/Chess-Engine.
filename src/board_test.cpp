
#include <iostream>
#include "board.h"

int main() {
    ACE::Board board{};
    ACE::initializeBoard(board);

    std::cout << "=== ACE MAKE MOVE TEST ===\n";

    // Pindahkan pion putih e2 ke e4
    ACE::Move move{
        ACE::E2,
        ACE::E4
    };

    bool success = ACE::makeMove(
        board, move, ACE::WHITE
    );

    if (!success) {
        std::cerr << "MOVE FAILED!\n";
        return 1;
    }

    bool oldSquareEmpty =
        !(board.pieces[ACE::WHITE][ACE::PAWN] &
          ACE::bit(ACE::E2));

    bool newSquareOccupied =
        board.pieces[ACE::WHITE][ACE::PAWN] &
        ACE::bit(ACE::E4);

    bool epCorrect =
        board.enPassantSquare == ACE::E3;

    if (oldSquareEmpty && newSquareOccupied && epCorrect) {
        std::cout << "Pawn moved: PASS\n";
        std::cout << "En Passant target: PASS\n";
        std::cout << "MAKE MOVE TEST PASSED!\n";
        return 0;
    }

    std::cerr << "MAKE MOVE TEST FAILED!\n";
    return 1;
}


#include <iostream>
#include "board.h"

int main() {
    ACE::Board board{};

    // Posisi awal En Passant
    board.pieces[ACE::WHITE][ACE::PAWN] =
        ACE::bit(ACE::E5);

    board.pieces[ACE::BLACK][ACE::PAWN] =
        ACE::bit(ACE::D5);

    board.enPassantSquare = ACE::D6;

    std::cout << "=== ACE EN PASSANT EXECUTION TEST ===\n";

    ACE::Move move{
        ACE::E5,
        ACE::D6,
        ACE::PIECE_TYPE_NB,
        true
    };

    bool success = ACE::makeMove(
        board, move, ACE::WHITE
    );

    if (!success) {
        std::cerr << "EN PASSANT EXECUTION FAILED!\n";
        return 1;
    }

    bool whiteMoved =
        board.pieces[ACE::WHITE][ACE::PAWN] &
        ACE::bit(ACE::D6);

    bool oldSquareEmpty =
        !(board.pieces[ACE::WHITE][ACE::PAWN] &
          ACE::bit(ACE::E5));

    bool blackCaptured =
        !(board.pieces[ACE::BLACK][ACE::PAWN] &
          ACE::bit(ACE::D5));

    bool epCleared = board.enPassantSquare == -1;

    if (whiteMoved && oldSquareEmpty &&
        blackCaptured && epCleared) {

        std::cout << "White pawn moved: PASS\n";
        std::cout << "Black pawn captured: PASS\n";
        std::cout << "En Passant cleared: PASS\n";
        std::cout << "EN PASSANT EXECUTION PASSED!\n";
        return 0;
    }

    std::cerr << "EN PASSANT EXECUTION TEST FAILED!\n";
    return 1;
}

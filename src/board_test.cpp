
#include <iostream>
#include "board.h"

int main() {
    ACE::Board board{};

    // Siapkan posisi untuk pengujian
    board.pieces[ACE::WHITE][ACE::PAWN] =
        ACE::bit(ACE::E4);

    board.pieces[ACE::BLACK][ACE::PAWN] =
        ACE::bit(ACE::D5);

    std::cout << "=== ACE CAPTURE TEST ===\n";

    // Pion putih menangkap pion hitam
    ACE::Move move{
        ACE::E4,
        ACE::D5
    };

    bool success = ACE::makeMove(
        board, move, ACE::WHITE
    );

    if (!success) {
        std::cerr << "CAPTURE FAILED!\n";
        return 1;
    }

    bool whiteAtTarget =
        board.pieces[ACE::WHITE][ACE::PAWN] &
        ACE::bit(ACE::D5);

    bool blackRemoved =
        !(board.pieces[ACE::BLACK][ACE::PAWN] &
          ACE::bit(ACE::D5));

    bool oldSquareEmpty =
        !(board.pieces[ACE::WHITE][ACE::PAWN] &
          ACE::bit(ACE::E4));

    if (whiteAtTarget && blackRemoved && oldSquareEmpty) {
        std::cout << "White pawn moved: PASS\n";
        std::cout << "Black pawn captured: PASS\n";
        std::cout << "CAPTURE TEST PASSED!\n";
        return 0;
    }

    std::cerr << "CAPTURE TEST FAILED!\n";
    return 1;
}

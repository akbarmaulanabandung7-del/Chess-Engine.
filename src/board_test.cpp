
#include <iostream>
#include "board.h"

bool testPromotion(ACE::PieceType promotion) {
    ACE::Board board{};

    board.pieces[ACE::WHITE][ACE::PAWN] =
        ACE::bit(ACE::A7);

    ACE::Move move{
        ACE::A7,
        ACE::A8,
        promotion,
        false
    };

    if (!ACE::makeMove(board, move, ACE::WHITE)) {
        return false;
    }

    bool pawnRemoved =
        !(board.pieces[ACE::WHITE][ACE::PAWN] &
          ACE::bit(ACE::A7)) &&
        !(board.pieces[ACE::WHITE][ACE::PAWN] &
          ACE::bit(ACE::A8));

    bool promotedPiecePresent =
        board.pieces[ACE::WHITE][promotion] &
        ACE::bit(ACE::A8);

    return pawnRemoved && promotedPiecePresent;
}

int main() {
    std::cout << "=== ACE PROMOTION EXECUTION TEST ===\n";

    bool queen = testPromotion(ACE::QUEEN);
    bool rook = testPromotion(ACE::ROOK);
    bool bishop = testPromotion(ACE::BISHOP);
    bool knight = testPromotion(ACE::KNIGHT);

    std::cout << "Queen promotion: "
              << (queen ? "PASS" : "FAIL") << "\n";

    std::cout << "Rook promotion: "
              << (rook ? "PASS" : "FAIL") << "\n";

    std::cout << "Bishop promotion: "
              << (bishop ? "PASS" : "FAIL") << "\n";

    std::cout << "Knight promotion: "
              << (knight ? "PASS" : "FAIL") << "\n";

    if (queen && rook && bishop && knight) {
        std::cout << "PROMOTION EXECUTION PASSED!\n";
        return 0;
    }

    std::cerr << "PROMOTION EXECUTION FAILED!\n";
    return 1;
}

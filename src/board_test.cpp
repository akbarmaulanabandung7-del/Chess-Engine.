#include <iostream>
#include "board.h"

int main() {
    ACE::Board board{};

    // Pion putih di a7
    board.pieces[ACE::WHITE][ACE::PAWN] =
        ACE::bit(ACE::A7);

    auto moves = ACE::generatePawnMoves(
        board, ACE::WHITE
    );

    std::cout << "=== ACE PAWN PROMOTION TEST ===\n";

    int promotionCount = 0;

    for (const auto& move : moves) {
        if (move.promotion != ACE::PIECE_TYPE_NB) {
            promotionCount++;

            std::cout << "Promotion detected: ";

            switch (move.promotion) {
                case ACE::QUEEN:
                    std::cout << "QUEEN\n";
                    break;
                case ACE::ROOK:
                    std::cout << "ROOK\n";
                    break;
                case ACE::BISHOP:
                    std::cout << "BISHOP\n";
                    break;
                case ACE::KNIGHT:
                    std::cout << "KNIGHT\n";
                    break;
                default:
                    break;
            }
        }
    }

    if (promotionCount == 4) {
        std::cout << "PAWN PROMOTION TEST PASSED!\n";
        return 0;
    }

    std::cerr << "PAWN PROMOTION TEST FAILED!\n";
    return 1;
}

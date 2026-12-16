#include "board.h"
#include <vector>

namespace ACE {

std::vector<Move> generatePawnMoves(
    const Board& board,
    Color color
) {
    std::vector<Move> moves;

    Bitboard pawns = board.pieces[color][PAWN];
    Bitboard occupied = board.allOccupied();

    while (pawns) {

        int from = __builtin_ctzll(pawns);
        pawns &= pawns - 1;

        int direction = (color == WHITE) ? 8 : -8;
        int startRank = (color == WHITE) ? 1 : 6;

        int to = from + direction;

        // Gerakan satu kotak
        if (to >= 0 && to < 64 && !(occupied & bit(to))) {

            moves.push_back({from, to});

            // Gerakan dua kotak dari posisi awal
            int rank = rankOf(from);

            if (rank == startRank) {

                int doubleTo = from + direction * 2;

                if (!(occupied & bit(doubleTo))) {
                    moves.push_back({from, doubleTo});
                }
            }
        }
    }

    return moves;
}

}

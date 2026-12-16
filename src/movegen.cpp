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
    Bitboard enemies = board.occupied(
        color == WHITE ? BLACK : WHITE
    );

    while (pawns) {

        int from = __builtin_ctzll(pawns);
        pawns &= pawns - 1;

        int direction = (color == WHITE) ? 8 : -8;
        int startRank = (color == WHITE) ? 1 : 6;

        int to = from + direction;

        // Gerakan satu kotak
        if (to >= 0 && to < 64 &&
            !(occupied & bit(to))) {

            moves.push_back({from, to});

            // Gerakan dua kotak
            if (rankOf(from) == startRank) {

                int doubleTo = from + direction * 2;

                if (!(occupied & bit(doubleTo))) {
                    moves.push_back({from, doubleTo});
                }
            }
        }

        // Menangkap secara diagonal
        int file = fileOf(from);

        int captureLeft = from + direction - 1;
        int captureRight = from + direction + 1;

        if (file > 0 &&
            captureLeft >= 0 && captureLeft < 64 &&
            (enemies & bit(captureLeft))) {

            moves.push_back({from, captureLeft});
        }

        if (file < 7 &&
            captureRight >= 0 && captureRight < 64 &&
            (enemies & bit(captureRight))) {

            moves.push_back({from, captureRight});
        }
    }

    return moves;
}

}

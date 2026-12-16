#include "board.h"
#include <vector>

namespace ACE {

void addPawnMove(
    std::vector<Move>& moves,
    int from,
    int to,
    Color color
) {
    int promotionRank = (color == WHITE) ? 7 : 0;

    if (rankOf(to) == promotionRank) {
        moves.push_back({from, to, QUEEN});
        moves.push_back({from, to, ROOK});
        moves.push_back({from, to, BISHOP});
        moves.push_back({from, to, KNIGHT});
    } else {
        moves.push_back({from, to, PIECE_TYPE_NB});
    }
}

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

        if (to >= 0 && to < 64 &&
            !(occupied & bit(to))) {

            addPawnMove(moves, from, to, color);

            if (rankOf(from) == startRank) {
                int doubleTo = from + direction * 2;

                if (!(occupied & bit(doubleTo))) {
                    moves.push_back({
                        from,
                        doubleTo,
                        PIECE_TYPE_NB
                    });
                }
            }
        }

        int file = fileOf(from);

        int captureLeft = from + direction - 1;
        int captureRight = from + direction + 1;

        if (file > 0 &&
            captureLeft >= 0 && captureLeft < 64 &&
            (enemies & bit(captureLeft))) {

            addPawnMove(moves, from, captureLeft, color);
        }

        if (file < 7 &&
            captureRight >= 0 && captureRight < 64 &&
            (enemies & bit(captureRight))) {

            addPawnMove(moves, from, captureRight, color);
        }
    }

    return moves;
}

}

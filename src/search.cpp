
#include "search.h"
#include <algorithm>
#include <limits>

namespace ACE {

int evaluatePosition(const Board& board) {
    const int pieceValues[PIECE_TYPE_NB] = {
        100,
        320,
        330,
        500,
        900,
        20000
    };

    int score = 0;

    for (int color = 0; color < COLOR_NB; ++color) {
        int sign = (color == WHITE) ? 1 : -1;

        for (int piece = 0; piece < PIECE_TYPE_NB; ++piece) {
            Bitboard pieces = board.pieces[color][piece];

            while (pieces) {
                score += sign * pieceValues[piece];
                pieces &= pieces - 1;
            }
        }
    }

    return board.sideToMove == WHITE ? score : -score;
}

int negamax(
    Board& board,
    int depth,
    int alpha,
    int beta,
    unsigned long long& nodes
) {
    ++nodes;

    if (depth == 0) {
        return evaluatePosition(board);
    }

    Color side = board.sideToMove;
    std::vector<Move> moves = generateLegalMoves(board, side);

    if (moves.empty()) {
        if (isKingInCheck(board, side)) {
            return -100000 - depth;
        }

        return 0;
    }

    int bestScore = std::numeric_limits<int>::min();

    for (const Move& move : moves) {
        Board child = board;

        if (!makeMove(child, move, side)) {
            continue;
        }

        int score = -negamax(
            child,
            depth - 1,
            -beta,
            -alpha,
            nodes
        );

        bestScore = std::max(bestScore, score);
        alpha = std::max(alpha, score);

        if (alpha >= beta) {
            break;
        }
    }

    return bestScore;
}

SearchResult findBestMove(Board& board, int depth) {
    SearchResult result{};

    result.score = std::numeric_limits<int>::min();
    result.depth = depth;
    result.nodes = 0;

    Color side = board.sideToMove;
    std::vector<Move> moves = generateLegalMoves(board, side);

    if (moves.empty()) {
        result.score = isKingInCheck(board, side) ? -100000 : 0;
        return result;
    }

    int alpha = std::numeric_limits<int>::min() + 1;
    int beta = std::numeric_limits<int>::max();

    for (const Move& move : moves) {
        Board child = board;

        if (!makeMove(child, move, side)) {
            continue;
        }

        int score = -negamax(
            child,
            depth - 1,
            -beta,
            -alpha,
            result.nodes
        );

        if (score > result.score) {
            result.score = score;
            result.bestMove = move;
        }

        alpha = std::max(alpha, score);
    }

    return result;
}

}

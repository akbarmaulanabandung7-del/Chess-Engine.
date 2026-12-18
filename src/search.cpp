
#include "search.h"
#include <algorithm>
#include <limits>

namespace ACE {

const int pieceValues[PIECE_TYPE_NB] = {
    100, 320, 330, 500, 900, 20000
};

int evaluatePosition(const Board& board) {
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

void orderMoves(
    const Board& board,
    std::vector<Move>& moves
) {
    Color side = board.sideToMove;
    Color enemy = (side == WHITE) ? BLACK : WHITE;

    auto moveScore = [&](const Move& move) {
        int score = 0;
        Bitboard fromMask = Bitboard(1) << move.from;
        Bitboard toMask = Bitboard(1) << move.to;

        int attackerValue = 0;
        int victimValue = 0;

        for (int piece = 0; piece < PIECE_TYPE_NB; ++piece) {
            if (board.pieces[side][piece] & fromMask)
                attackerValue = pieceValues[piece];

            if (board.pieces[enemy][piece] & toMask)
                victimValue = pieceValues[piece];
        }

        if (move.enPassant)
            victimValue = pieceValues[PAWN];

        if (victimValue > 0)
            score += 10000 + victimValue * 10 - attackerValue;

        if (move.promotion != PIECE_TYPE_NB)
            score += 8000 + pieceValues[move.promotion];

        if (move.castling)
            score += 500;

        return score;
    };

    std::stable_sort(
        moves.begin(),
        moves.end(),
        [&](const Move& a, const Move& b) {
            return moveScore(a) > moveScore(b);
        }
    );
}

int negamax(
    Board& board,
    int depth,
    int alpha,
    int beta,
    unsigned long long& nodes
) {
    ++nodes;

    if (depth == 0)
        return evaluatePosition(board);

    Color side = board.sideToMove;
    std::vector<Move> moves = generateLegalMoves(board, side);

    if (moves.empty()) {
        if (isKingInCheck(board, side))
            return -100000 - depth;

        return 0;
    }

    orderMoves(board, moves);

    int bestScore = std::numeric_limits<int>::min();

    for (const Move& move : moves) {
        Board child = board;

        if (!makeMove(child, move, side))
            continue;

        int score = -negamax(
            child,
            depth - 1,
            -beta,
            -alpha,
            nodes
        );

        bestScore = std::max(bestScore, score);
        alpha = std::max(alpha, score);

        if (alpha >= beta)
            break;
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

    orderMoves(board, moves);

    int alpha = std::numeric_limits<int>::min() + 1;
    int beta = std::numeric_limits<int>::max();

    for (const Move& move : moves) {
        Board child = board;

        if (!makeMove(child, move, side))
            continue;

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

SearchResult iterativeDeepening(
    Board& board,
    int maxDepth
) {
    SearchResult result{};

    result.score = std::numeric_limits<int>::min();
    result.depth = 0;
    result.nodes = 0;

    if (maxDepth < 1)
        return result;

    for (int depth = 1; depth <= maxDepth; ++depth) {
        SearchResult current = findBestMove(board, depth);

        result.nodes += current.nodes;
        result.bestMove = current.bestMove;
        result.score = current.score;
        result.depth = current.depth;
    }

    return result;
}

}

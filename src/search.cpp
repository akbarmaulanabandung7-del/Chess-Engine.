
#include "search.h"
#include <algorithm>
#include <limits>

namespace ACE {

static std::unordered_map<std::uint64_t, TTEntry> transpositionTable;

const int pieceValues[PIECE_TYPE_NB] = {
    100, 320, 330, 500, 900, 20000
};

static std::uint64_t mixHash(std::uint64_t value) {
    value ^= value >> 30;
    value *= 0xbf58476d1ce4e5b9ULL;
    value ^= value >> 27;
    value *= 0x94d049bb133111ebULL;
    value ^= value >> 31;
    return value;
}

std::uint64_t computePositionKey(const Board& board) {
    std::uint64_t key = 0;

    for (int color = 0; color < COLOR_NB; ++color) {
        for (int piece = 0; piece < PIECE_TYPE_NB; ++piece) {
            Bitboard pieces = board.pieces[color][piece];

            while (pieces) {
                int square = __builtin_ctzll(pieces);

                std::uint64_t value =
                    1ULL +
                    square +
                    64ULL * piece +
                    384ULL * color;

                key ^= mixHash(value);

                pieces &= pieces - 1;
            }
        }
    }

    key ^= mixHash(1000 + board.sideToMove);
    key ^= mixHash(1010 + board.enPassantSquare);

    key ^= mixHash(1020 + board.whiteKingSide);
    key ^= mixHash(1030 + board.whiteQueenSide);
    key ^= mixHash(1040 + board.blackKingSide);
    key ^= mixHash(1050 + board.blackQueenSide);

    return key;
}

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

    const int originalAlpha = alpha;
    const std::uint64_t key = computePositionKey(board);

    auto entry = transpositionTable.find(key);

    if (entry != transpositionTable.end() &&
        entry->second.depth >= depth) {

        const TTEntry& tt = entry->second;

        if (tt.flag == TT_EXACT)
            return tt.score;

        if (tt.flag == TT_LOWERBOUND && tt.score >= beta)
            return tt.score;

        if (tt.flag == TT_UPPERBOUND && tt.score <= alpha)
            return tt.score;
    }

    Color side = board.sideToMove;
    std::vector<Move> moves = generateLegalMoves(board, side);

    if (moves.empty()) {
        if (isKingInCheck(board, side))
            return -100000 - depth;

        return 0;
    }

    orderMoves(board, moves);

    if (entry != transpositionTable.end()) {
        const Move& ttMove = entry->second.bestMove;

        for (auto it = moves.begin(); it != moves.end(); ++it) {
            if (it->from == ttMove.from &&
                it->to == ttMove.to &&
                it->promotion == ttMove.promotion) {
                std::iter_swap(moves.begin(), it);
                break;
            }
        }
    }

    int bestScore = std::numeric_limits<int>::min();
    Move bestMove = moves.front();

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

        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }

        alpha = std::max(alpha, score);

        if (alpha >= beta)
            break;
    }

    TTFlag flag = TT_EXACT;

    if (bestScore <= originalAlpha)
        flag = TT_UPPERBOUND;
    else if (bestScore >= beta)
        flag = TT_LOWERBOUND;

    if (transpositionTable.size() > 500000)
        transpositionTable.clear();

    transpositionTable[key] = {
        key,
        depth,
        bestScore,
        flag,
        bestMove
    };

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

    std::uint64_t key = computePositionKey(board);
    auto entry = transpositionTable.find(key);

    if (entry != transpositionTable.end()) {
        const Move& ttMove = entry->second.bestMove;

        for (auto it = moves.begin(); it != moves.end(); ++it) {
            if (it->from == ttMove.from &&
                it->to == ttMove.to &&
                it->promotion == ttMove.promotion) {
                std::iter_swap(moves.begin(), it);
                break;
            }
        }
    }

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

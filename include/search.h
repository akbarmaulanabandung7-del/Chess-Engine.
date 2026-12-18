
#ifndef ACE_SEARCH_H
#define ACE_SEARCH_H

#include "board.h"
#include <cstdint>
#include <unordered_map>
#include <vector>

namespace ACE {

struct SearchResult {
    Move bestMove;
    int score;
    int depth;
    unsigned long long nodes;
    std::vector<Move> principalVariation;
};

enum TTFlag {
    TT_EXACT,
    TT_LOWERBOUND,
    TT_UPPERBOUND
};

struct TTEntry {
    std::uint64_t key;
    int depth;
    int score;
    TTFlag flag;
    Move bestMove;
};

int evaluatePosition(const Board& board);

int quiescenceSearch(
    Board& board,
    int alpha,
    int beta,
    unsigned long long& nodes,
    int qDepth = 0
);

void orderMoves(
    const Board& board,
    std::vector<Move>& moves
);

int negamax(
    Board& board,
    int depth,
    int alpha,
    int beta,
    unsigned long long& nodes
);

SearchResult findBestMove(
    Board& board,
    int depth
);

SearchResult iterativeDeepening(
    Board& board,
    int maxDepth
);

std::uint64_t computePositionKey(const Board& board);

}

#endif

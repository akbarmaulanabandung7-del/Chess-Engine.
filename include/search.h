
#ifndef ACE_SEARCH_H
#define ACE_SEARCH_H

#include "board.h"

namespace ACE {

struct SearchResult {
    Move bestMove;
    int score;
    int depth;
    unsigned long long nodes;
};

int evaluatePosition(const Board& board);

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

}

#endif

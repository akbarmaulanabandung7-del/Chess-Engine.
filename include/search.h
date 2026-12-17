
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

}

#endif

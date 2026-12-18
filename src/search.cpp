
#include "search.h"
#include <algorithm>
#include <limits>

namespace ACE {

static std::unordered_map<std::uint64_t, TTEntry> transpositionTable;

const int pieceValues[PIECE_TYPE_NB] = {
    100, 320, 330, 500, 900, 20000
};

// PIECE-SQUARE TABLES

static const int pawnTable[64] = {
     0,  0,  0,  0,  0,  0,  0,  0,
    50, 50, 50, 50, 50, 50, 50, 50,
    10, 10, 20, 30, 30, 20, 10, 10,
     5,  5, 10, 25, 25, 10,  5,  5,
     0,  0,  0, 20, 20,  0,  0,  0,
     5, -5,-10,  0,  0,-10, -5,  5,
     5, 10, 10,-20,-20, 10, 10,  5,
     0,  0,  0,  0,  0,  0,  0,  0
};

static const int knightTable[64] = {
   -50,-40,-30,-30,-30,-30,-40,-50,
   -40,-20,  0,  0,  0,  0,-20,-40,
   -30,  0, 10, 15, 15, 10,  0,-30,
   -30,  5, 15, 20, 20, 15,  5,-30,
   -30,  0, 15, 20, 20, 15,  0,-30,
   -30,  5, 10, 15, 15, 10,  5,-30,
   -40,-20,  0,  5,  5,  0,-20,-40,
   -50,-40,-30,-30,-30,-30,-40,-50
};

static const int bishopTable[64] = {
   -20,-10,-10,-10,-10,-10,-10,-20,
   -10,  5,  0,  0,  0,  0,  5,-10,
   -10, 10, 10, 10, 10, 10,  0,-10,
   -10,  0, 10, 10, 10, 10,  0,-10,
   -10,  5,  5, 10, 10,  5,  5,-10,
   -10,  0,  5, 10, 10,  5,  0,-10,
   -10,  0,  0,  0,  0,  0,  0,-10,
   -20,-10,-10,-10,-10,-10,-10,-20
};

static const int rookTable[64] = {
     0,  0,  0,  5,  5,  0,  0,  0,
     5, 10, 10, 10, 10, 10, 10,  5,
    -5,  0,  0,  0,  0,  0,  0, -5,
    -5,  0,  0,  0,  0,  0,  0, -5,
    -5,  0,  0,  0,  0,  0,  0, -5,
    -5,  0,  0,  0,  0,  0,  0, -5,
    -5,  0,  0,  0,  0,  0,  0, -5,
     0,  0,  0,  5,  5,  0,  0,  0
};

static const int queenTable[64] = {
   -20,-10,-10, -5, -5,-10,-10,-20,
   -10,  0,  0,  0,  0,  0,  0,-10,
   -10,  0,  5,  5,  5,  5,  0,-10,
    -5,  0,  5,  5,  5,  5,  0, -5,
     0,  0,  5,  5,  5,  5,  0, -5,
   -10,  5,  5,  5,  5,  5,  0,-10,
   -10,  0,  5,  0,  0,  0,  0,-10,
   -20,-10,-10, -5, -5,-10,-10,-20
};

static const int kingTable[64] = {
   -30,-40,-40,-50,-50,-40,-40,-30,
   -30,-40,-40,-50,-50,-40,-40,-30,
   -30,-40,-40,-50,-50,-40,-40,-30,
   -30,-40,-40,-50,-50,-40,-40,-30,
   -20,-30,-30,-40,-40,-30,-30,-20,
   -10,-20,-20,-20,-20,-20,-20,-10,
    20, 20,  0,  0,  0,  0, 20, 20,
    20, 30, 10,  0,  0, 10, 30, 20
};

static const int kingEndgameTable[64] = {
    -50,-30,-30,-30,-30,-30,-30,-50,
    -30,-10,  0,  0,  0,  0,-10,-30,
    -30,  0, 20, 30, 30, 20,  0,-30,
    -30,  0, 30, 40, 40, 30,  0,-30,
    -30,  0, 30, 40, 40, 30,  0,-30,
    -30,  0, 20, 30, 30, 20,  0,-30,
    -30,-10,  0,  0,  0,  0,-10,-30,
    -50,-30,-30,-30,-30,-30,-30,-50
};

static const int* pieceTables[PIECE_TYPE_NB] = {
    pawnTable,
    knightTable,
    bishopTable,
    rookTable,
    queenTable,
    kingTable
};

// HASH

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
                    1ULL + square + 64ULL * piece + 384ULL * color;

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

// GAME PHASE

static int calculateGamePhase(const Board& board) {
    const int phaseValues[PIECE_TYPE_NB] = {
        0, 1, 1, 2, 4, 0
    };

    int phase = 0;

    for (int color = 0; color < COLOR_NB; ++color) {
        for (int piece = KNIGHT; piece <= QUEEN; ++piece) {
            int count = __builtin_popcountll(
                board.pieces[color][piece]
            );

            phase += count * phaseValues[piece];
        }
    }

    return std::min(phase, 24);
}

// PAWN STRUCTURE EVALUATION

static int evaluatePawnStructure(
    const Board& board,
    Color color
) {
    Color enemy = (color == WHITE) ? BLACK : WHITE;

    Bitboard ownPawns = board.pieces[color][PAWN];
    Bitboard enemyPawns = board.pieces[enemy][PAWN];

    int score = 0;

    for (int file = 0; file < 8; ++file) {
        int count = 0;

        for (int rank = 0; rank < 8; ++rank) {
            int square = rank * 8 + file;

            if (ownPawns & (Bitboard(1) << square))
                ++count;
        }

        if (count > 1)
            score -= (count - 1) * 15;
    }

    Bitboard pawns = ownPawns;

    while (pawns) {
        int square = __builtin_ctzll(pawns);

        int file = square % 8;
        int rank = square / 8;

        bool hasNeighborPawn = false;

        for (int r = 0; r < 8; ++r) {
            if (file > 0) {
                int neighbor = r * 8 + file - 1;

                if (ownPawns & (Bitboard(1) << neighbor))
                    hasNeighborPawn = true;
            }

            if (file < 7) {
                int neighbor = r * 8 + file + 1;

                if (ownPawns & (Bitboard(1) << neighbor))
                    hasNeighborPawn = true;
            }
        }

        if (!hasNeighborPawn)
            score -= 12;

        bool passed = true;

        Bitboard enemyScan = enemyPawns;

        while (enemyScan) {
            int enemySquare = __builtin_ctzll(enemyScan);

            int enemyFile = enemySquare % 8;
            int enemyRank = enemySquare / 8;

            if (enemyFile >= file - 1 &&
                enemyFile <= file + 1) {

                if (color == WHITE && enemyRank > rank)
                    passed = false;

                if (color == BLACK && enemyRank < rank)
                    passed = false;
            }

            enemyScan &= enemyScan - 1;
        }

        if (passed) {
            int advance = (color == WHITE)
                ? rank
                : 7 - rank;

            score += 10 + advance * advance * 5;
        }

        pawns &= pawns - 1;
    }

    return score;
}

// BISHOP PAIR EVALUATION

static int evaluateBishopPair(const Board& board, Color color) {
    int bishopCount = __builtin_popcountll(
        board.pieces[color][BISHOP]
    );

    return bishopCount >= 2 ? 30 : 0;
}

// ROOK OPEN FILE EVALUATION

static int evaluateRookFiles(const Board& board, Color color) {
    Color enemy = (color == WHITE) ? BLACK : WHITE;

    Bitboard ownPawns = board.pieces[color][PAWN];
    Bitboard enemyPawns = board.pieces[enemy][PAWN];
    Bitboard rooks = board.pieces[color][ROOK];

    int score = 0;

    while (rooks) {
        int square = __builtin_ctzll(rooks);
        int file = square % 8;

        Bitboard fileMask =
            0x0101010101010101ULL << file;

        bool ownPawnOnFile =
            (ownPawns & fileMask) != 0;

        bool enemyPawnOnFile =
            (enemyPawns & fileMask) != 0;

        if (!ownPawnOnFile && !enemyPawnOnFile)
            score += 20;
        else if (!ownPawnOnFile && enemyPawnOnFile)
            score += 10;

        rooks &= rooks - 1;
    }

    return score;
}

// ROOK SEVENTH RANK EVALUATION

static int evaluateRookSeventhRank(
    const Board& board,
    Color color
) {
    Bitboard rooks = board.pieces[color][ROOK];
    int score = 0;

    while (rooks) {
        int square = __builtin_ctzll(rooks);
        int rank = square / 8;

        if (color == WHITE && rank == 6)
            score += 20;

        if (color == BLACK && rank == 1)
            score += 20;

        rooks &= rooks - 1;
    }

    return score;
}

// ROOK CONNECTED EVALUATION

static int evaluateConnectedRooks(
    const Board& board,
    Color color
) {
    Bitboard rooks = board.pieces[color][ROOK];
    Bitboard occupied = 0;

    for (int c = 0; c < COLOR_NB; ++c) {
        for (int p = 0; p < PIECE_TYPE_NB; ++p) {
            occupied |= board.pieces[c][p];
        }
    }

    int score = 0;

    for (int from = 0; from < 64; ++from) {
        if (!(rooks & (Bitboard(1) << from)))
            continue;

        for (int to = from + 1; to < 64; ++to) {
            if (!(rooks & (Bitboard(1) << to)))
                continue;

            int fromFile = from % 8;
            int fromRank = from / 8;
            int toFile = to % 8;
            int toRank = to / 8;

            if (fromFile != toFile && fromRank != toRank)
                continue;

            int fileStep = (toFile > fromFile) ? 1 :
                           (toFile < fromFile) ? -1 : 0;

            int rankStep = (toRank > fromRank) ? 1 :
                           (toRank < fromRank) ? -1 : 0;

            int file = fromFile + fileStep;
            int rank = fromRank + rankStep;

            bool blocked = false;

            while (file != toFile || rank != toRank) {
                int square = rank * 8 + file;
                Bitboard mask = Bitboard(1) << square;

                if (occupied & mask) {
                    blocked = true;
                    break;
                }

                file += fileStep;
                rank += rankStep;
            }

            if (!blocked)
                score += 15;
        }
    }

    return score;
}

// ROOK OPEN RANK EVALUATION

static int evaluateRookOpenRank(
    const Board& board,
    Color color
) {
    Bitboard ownPawns = board.pieces[color][PAWN];

    Color enemy = (color == WHITE) ? BLACK : WHITE;
    Bitboard enemyPawns = board.pieces[enemy][PAWN];

    Bitboard rooks = board.pieces[color][ROOK];
    int score = 0;

    while (rooks) {
        int square = __builtin_ctzll(rooks);
        int rank = square / 8;

        Bitboard rankMask = 0xFFULL << (rank * 8);

        bool ownPawnOnRank =
            (ownPawns & rankMask) != 0;

        bool enemyPawnOnRank =
            (enemyPawns & rankMask) != 0;

        if (!ownPawnOnRank && !enemyPawnOnRank)
            score += 10;

        rooks &= rooks - 1;
    }

    return score;
}

// KNIGHT OUTPOST EVALUATION

static int evaluateKnightOutposts(
    const Board& board,
    Color color
) {
    Color enemy = (color == WHITE) ? BLACK : WHITE;

    Bitboard ownPawns = board.pieces[color][PAWN];
    Bitboard enemyPawns = board.pieces[enemy][PAWN];
    Bitboard knights = board.pieces[color][KNIGHT];

    int score = 0;

    while (knights) {
        int square = __builtin_ctzll(knights);

        int file = square % 8;
        int rank = square / 8;

        int relativeRank = (color == WHITE)
            ? rank
            : 7 - rank;

        if (relativeRank < 2 || relativeRank > 5) {
            knights &= knights - 1;
            continue;
        }

        if (file < 1 || file > 6) {
            knights &= knights - 1;
            continue;
        }

        bool supported = false;

        int supportRank = (color == WHITE)
            ? rank - 1
            : rank + 1;

        if (supportRank >= 0 && supportRank < 8) {
            for (int df = -1; df <= 1; df += 2) {
                int supportFile = file + df;

                if (supportFile < 0 || supportFile >= 8)
                    continue;

                int supportSquare =
                    supportRank * 8 + supportFile;

                if (ownPawns &
                    (Bitboard(1) << supportSquare)) {
                    supported = true;
                }
            }
        }

        bool challenged = false;

        Bitboard enemyScan = enemyPawns;

        while (enemyScan) {
            int enemySquare = __builtin_ctzll(enemyScan);

            int enemyFile = enemySquare % 8;
            int enemyRank = enemySquare / 8;

            if (enemyFile == file - 1 ||
                enemyFile == file + 1) {

                if (color == WHITE && enemyRank > rank)
                    challenged = true;

                if (color == BLACK && enemyRank < rank)
                    challenged = true;
            }

            enemyScan &= enemyScan - 1;
        }

        if (supported && !challenged)
            score += 20;

        knights &= knights - 1;
    }

    return score;
}

// KNIGHT MOBILITY EVALUATION

static int evaluateKnightMobility(
    const Board& board,
    Color color
) {
    Bitboard knights = board.pieces[color][KNIGHT];

    Bitboard ownPieces = 0;

    for (int piece = 0; piece < PIECE_TYPE_NB; ++piece) {
        ownPieces |= board.pieces[color][piece];
    }

    const int knightMoves[8][2] = {
        { 1,  2},
        { 2,  1},
        {-1,  2},
        {-2,  1},
        { 1, -2},
        { 2, -1},
        {-1, -2},
        {-2, -1}
    };

    int score = 0;

    while (knights) {
        int square = __builtin_ctzll(knights);

        int file = square % 8;
        int rank = square / 8;

        for (const auto& move : knightMoves) {
            int targetFile = file + move[0];
            int targetRank = rank + move[1];

            if (targetFile < 0 || targetFile >= 8 ||
                targetRank < 0 || targetRank >= 8) {
                continue;
            }

            int targetSquare = targetRank * 8 + targetFile;

            if (!(ownPieces & (Bitboard(1) << targetSquare))) {
                score += 4;
            }
        }

        knights &= knights - 1;
    }

    return score;
}

// EVALUATION

int evaluatePosition(const Board& board) {
    int score = 0;
    int phase = calculateGamePhase(board);

    for (int color = 0; color < COLOR_NB; ++color) {
        int sign = (color == WHITE) ? 1 : -1;

        for (int piece = 0; piece < PIECE_TYPE_NB; ++piece) {
            Bitboard pieces = board.pieces[color][piece];

            while (pieces) {
                int square = __builtin_ctzll(pieces);

                int tableSquare =
                    (color == WHITE) ? square : square ^ 56;

                int positionalValue;

                if (piece == KING) {
                    int middleValue = kingTable[tableSquare];
                    int endValue = kingEndgameTable[tableSquare];

                    positionalValue =
                        (middleValue * phase +
                         endValue * (24 - phase)) / 24;
                } else {
                    positionalValue =
                        pieceTables[piece][tableSquare];
                }

                score += sign * (
                    pieceValues[piece] + positionalValue
                );

                pieces &= pieces - 1;
            }
        }

        Color currentColor = static_cast<Color>(color);

        score += sign * evaluatePawnStructure(
            board, currentColor
        );

        score += sign * evaluateBishopPair(
            board, currentColor
        );

        score += sign * evaluateRookFiles(
            board, currentColor
        );

        score += sign * evaluateRookSeventhRank(
            board, currentColor
        );

        score += sign * evaluateConnectedRooks(
            board, currentColor
        );

        score += sign * evaluateRookOpenRank(
            board, currentColor
        );

        score += sign * evaluateKnightOutposts(
            board, currentColor
        );

        score += sign * evaluateKnightMobility(
            board, currentColor
        );
    }

    return board.sideToMove == WHITE ? score : -score;
}

// MOVE ORDERING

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

// QUIESCENCE SEARCH

int quiescenceSearch(
    Board& board,
    int alpha,
    int beta,
    unsigned long long& nodes,
    int qDepth
) {
    ++nodes;

    Color side = board.sideToMove;
    bool inCheck = isKingInCheck(board, side);

    int standPat = evaluatePosition(board);

    if (!inCheck) {
        if (standPat >= beta)
            return beta;

        alpha = std::max(alpha, standPat);
    }

    std::vector<Move> moves = generateLegalMoves(board, side);

    if (moves.empty()) {
        if (inCheck)
            return -100000 - qDepth;

        return 0;
    }

    if (qDepth >= 8) {
        if (!inCheck)
            return alpha;

        int bestScore = std::numeric_limits<int>::min();

        for (const Move& move : moves) {
            Board child = board;

            if (!makeMove(child, move, side))
                continue;

            int score = -evaluatePosition(child);
            bestScore = std::max(bestScore, score);
        }

        return bestScore;
    }

    if (!inCheck) {
        std::vector<Move> captures;

        for (const Move& move : moves) {
            Bitboard target = Bitboard(1) << move.to;
            bool isCapture = false;

            Color enemy = (side == WHITE) ? BLACK : WHITE;

            for (int piece = 0; piece < PIECE_TYPE_NB; ++piece) {
                if (board.pieces[enemy][piece] & target)
                    isCapture = true;
            }

            if (move.enPassant ||
                isCapture ||
                move.promotion != PIECE_TYPE_NB) {
                captures.push_back(move);
            }
        }

        moves = captures;
    }

    orderMoves(board, moves);

    for (const Move& move : moves) {
        Board child = board;

        if (!makeMove(child, move, side))
            continue;

        int score = -quiescenceSearch(
            child,
            -beta,
            -alpha,
            nodes,
            qDepth + 1
        );

        if (score >= beta)
            return beta;

        alpha = std::max(alpha, score);
    }

    return alpha;
}

// NEGAMAX + ALPHA-BETA + TRANSPOSITION TABLE

int negamax(
    Board& board,
    int depth,
    int alpha,
    int beta,
    unsigned long long& nodes
) {
    ++nodes;

    if (depth <= 0) {
        return quiescenceSearch(
            board,
            alpha,
            beta,
            nodes,
            0
        );
    }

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

// FIND BEST MOVE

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

// ITERATIVE DEEPENING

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

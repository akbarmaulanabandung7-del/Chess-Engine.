
#include "search.h"
#include <algorithm>
#include <limits>

namespace ACE {

static std::unordered_map<std::uint64_t, TTEntry> transpositionTable;

// KILLER MOVE HEURISTIC
static constexpr int MAX_PLY = 128;
static Move killerMoves[MAX_PLY][2]{};

static bool sameMove(const Move& a, const Move& b) {
    return a.from == b.from && a.to == b.to &&
           a.promotion == b.promotion;
}

static bool isKillerMove(const Move& move, int ply) {
    if (ply < 0 || ply >= MAX_PLY) return false;
    return sameMove(move, killerMoves[ply][0]) ||
           sameMove(move, killerMoves[ply][1]);
}

static void storeKillerMove(const Move& move, int ply) {
    if (ply < 0 || ply >= MAX_PLY) return;
    if (sameMove(move, killerMoves[ply][0])) return;
    killerMoves[ply][1] = killerMoves[ply][0];
    killerMoves[ply][0] = move;
}

// HISTORY HEURISTIC
static int historyHeuristic[COLOR_NB][64][64]{};

static void updateHistory(Color side, const Move& move, int depth) {
    if (move.from < 0 || move.from >= 64 ||
        move.to < 0 || move.to >= 64) return;

    int& score = historyHeuristic[side][move.from][move.to];
    int bonus = std::min(2048, depth * depth * 16);
    score += bonus - (score * bonus / 16384);
    score = std::clamp(score, -16384, 16384);
}

// COUNTERMOVE HEURISTIC
static Move counterMoves[COLOR_NB][64][64]{};
static bool counterMoveValid[COLOR_NB][64][64]{};

static bool hasPreviousMove(const Move& move) {
    return move.from >= 0 && move.from < 64 &&
           move.to >= 0 && move.to < 64;
}

static bool isCounterMove(Color side, const Move& previousMove,
                          const Move& currentMove) {
    if (!hasPreviousMove(previousMove)) return false;
    return counterMoveValid[side][previousMove.from][previousMove.to] &&
           sameMove(counterMoves[side][previousMove.from][previousMove.to],
                    currentMove);
}

static void storeCounterMove(Color side, const Move& previousMove,
                             const Move& currentMove) {
    if (!hasPreviousMove(previousMove)) return;
    counterMoves[side][previousMove.from][previousMove.to] = currentMove;
    counterMoveValid[side][previousMove.from][previousMove.to] = true;
}

// PIECE VALUES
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
    pawnTable, knightTable, bishopTable, rookTable, queenTable, kingTable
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
    const int phaseValues[PIECE_TYPE_NB] = {0, 1, 1, 2, 4, 0};

    int phase = 0;

    for (int color = 0; color < COLOR_NB; ++color) {
        for (int piece = KNIGHT; piece <= QUEEN; ++piece) {
            int count = __builtin_popcountll(board.pieces[color][piece]);
            phase += count * phaseValues[piece];
        }
    }

    return std::min(phase, 24);
}

// PAWN STRUCTURE
static int evaluatePawnStructure(const Board& board, Color color) {
    Color enemy = color == WHITE ? BLACK : WHITE;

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
            if (file > 0 &&
                (ownPawns & (Bitboard(1) << (r * 8 + file - 1))))
                hasNeighborPawn = true;

            if (file < 7 &&
                (ownPawns & (Bitboard(1) << (r * 8 + file + 1))))
                hasNeighborPawn = true;
        }

        if (!hasNeighborPawn)
            score -= 12;

        bool passed = true;
        Bitboard enemyScan = enemyPawns;

        while (enemyScan) {
            int enemySquare = __builtin_ctzll(enemyScan);
            int enemyFile = enemySquare % 8;
            int enemyRank = enemySquare / 8;

            if (enemyFile >= file - 1 && enemyFile <= file + 1) {
                if (color == WHITE && enemyRank > rank)
                    passed = false;

                if (color == BLACK && enemyRank < rank)
                    passed = false;
            }

            enemyScan &= enemyScan - 1;
        }

        if (passed) {
            int advance = color == WHITE ? rank : 7 - rank;
            score += 10 + advance * advance * 5;
        }

        pawns &= pawns - 1;
    }

    return score;
}

// BISHOP PAIR
static int evaluateBishopPair(const Board& board, Color color) {
    int count = __builtin_popcountll(board.pieces[color][BISHOP]);
    return count >= 2 ? 30 : 0;
}

// ROOK FILES
static int evaluateRookFiles(const Board& board, Color color) {
    Color enemy = color == WHITE ? BLACK : WHITE;

    Bitboard ownPawns = board.pieces[color][PAWN];
    Bitboard enemyPawns = board.pieces[enemy][PAWN];
    Bitboard rooks = board.pieces[color][ROOK];

    int score = 0;

    while (rooks) {
        int square = __builtin_ctzll(rooks);
        int file = square % 8;

        Bitboard mask = 0x0101010101010101ULL << file;

        bool own = (ownPawns & mask) != 0;
        bool opposing = (enemyPawns & mask) != 0;

        if (!own && !opposing) score += 20;
        else if (!own && opposing) score += 10;

        rooks &= rooks - 1;
    }

    return score;
}

// ROOK SEVENTH RANK
static int evaluateRookSeventhRank(const Board& board, Color color) {
    Bitboard rooks = board.pieces[color][ROOK];
    int score = 0;

    while (rooks) {
        int square = __builtin_ctzll(rooks);
        int rank = square / 8;

        if (color == WHITE && rank == 6) score += 20;
        if (color == BLACK && rank == 1) score += 20;

        rooks &= rooks - 1;
    }

    return score;
}

// CONNECTED ROOKS
static int evaluateConnectedRooks(const Board& board, Color color) {
    Bitboard rooks = board.pieces[color][ROOK];
    Bitboard occupied = 0;

    for (int c = 0; c < COLOR_NB; ++c)
        for (int p = 0; p < PIECE_TYPE_NB; ++p)
            occupied |= board.pieces[c][p];

    int score = 0;

    for (int from = 0; from < 64; ++from) {
        if (!(rooks & (Bitboard(1) << from))) continue;

        for (int to = from + 1; to < 64; ++to) {
            if (!(rooks & (Bitboard(1) << to))) continue;

            int ff = from % 8, fr = from / 8;
            int tf = to % 8, tr = to / 8;

            if (ff != tf && fr != tr) continue;

            int fs = tf > ff ? 1 : tf < ff ? -1 : 0;
            int rs = tr > fr ? 1 : tr < fr ? -1 : 0;

            int file = ff + fs;
            int rank = fr + rs;

            bool blocked = false;

            while (file != tf || rank != tr) {
                int square = rank * 8 + file;

                if (occupied & (Bitboard(1) << square)) {
                    blocked = true;
                    break;
                }

                file += fs;
                rank += rs;
            }

            if (!blocked) score += 15;
        }
    }

    return score;
}

// ROOK OPEN RANK
static int evaluateRookOpenRank(const Board& board, Color color) {
    Color enemy = color == WHITE ? BLACK : WHITE;

    Bitboard ownPawns = board.pieces[color][PAWN];
    Bitboard enemyPawns = board.pieces[enemy][PAWN];
    Bitboard rooks = board.pieces[color][ROOK];

    int score = 0;

    while (rooks) {
        int square = __builtin_ctzll(rooks);
        int rank = square / 8;

        Bitboard mask = 0xFFULL << (rank * 8);

        if (!(ownPawns & mask) && !(enemyPawns & mask))
            score += 10;

        rooks &= rooks - 1;
    }

    return score;
}

// KNIGHT OUTPOSTS
static int evaluateKnightOutposts(const Board& board, Color color) {
    Color enemy = color == WHITE ? BLACK : WHITE;

    Bitboard ownPawns = board.pieces[color][PAWN];
    Bitboard enemyPawns = board.pieces[enemy][PAWN];
    Bitboard knights = board.pieces[color][KNIGHT];

    int score = 0;

    while (knights) {
        int square = __builtin_ctzll(knights);
        int file = square % 8;
        int rank = square / 8;

        int relativeRank = color == WHITE ? rank : 7 - rank;

        if (relativeRank < 2 || relativeRank > 5 ||
            file < 1 || file > 6) {
            knights &= knights - 1;
            continue;
        }

        bool supported = false;

        int supportRank = color == WHITE ? rank - 1 : rank + 1;

        if (supportRank >= 0 && supportRank < 8) {
            for (int df = -1; df <= 1; df += 2) {
                int sf = file + df;

                if (sf < 0 || sf >= 8) continue;

                int ss = supportRank * 8 + sf;

                if (ownPawns & (Bitboard(1) << ss))
                    supported = true;
            }
        }

        bool challenged = false;
        Bitboard scan = enemyPawns;

        while (scan) {
            int enemySquare = __builtin_ctzll(scan);
            int ef = enemySquare % 8;
            int er = enemySquare / 8;

            if (ef == file - 1 || ef == file + 1) {
                if (color == WHITE && er > rank)
                    challenged = true;

                if (color == BLACK && er < rank)
                    challenged = true;
            }

            scan &= scan - 1;
        }

        if (supported && !challenged)
            score += 20;

        knights &= knights - 1;
    }

    return score;
}

// KNIGHT MOBILITY
static int evaluateKnightMobility(const Board& board, Color color) {
    Bitboard knights = board.pieces[color][KNIGHT];
    Bitboard ownPieces = 0;

    for (int p = 0; p < PIECE_TYPE_NB; ++p)
        ownPieces |= board.pieces[color][p];

    const int moves[8][2] = {
        {1,2}, {2,1}, {-1,2}, {-2,1},
        {1,-2}, {2,-1}, {-1,-2}, {-2,-1}
    };

    int score = 0;

    while (knights) {
        int square = __builtin_ctzll(knights);
        int file = square % 8;
        int rank = square / 8;

        for (const auto& move : moves) {
            int tf = file + move[0];
            int tr = rank + move[1];

            if (tf < 0 || tf >= 8 || tr < 0 || tr >= 8)
                continue;

            int target = tr * 8 + tf;

            if (!(ownPieces & (Bitboard(1) << target)))
                score += 4;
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
        int sign = color == WHITE ? 1 : -1;

        for (int piece = 0; piece < PIECE_TYPE_NB; ++piece) {
            Bitboard pieces = board.pieces[color][piece];

            while (pieces) {
                int square = __builtin_ctzll(pieces);
                int tableSquare = color == WHITE ? square : square ^ 56;

                int positionalValue;

                if (piece == KING) {
                    int middle = kingTable[tableSquare];
                    int end = kingEndgameTable[tableSquare];

                    positionalValue =
                        (middle * phase + end * (24 - phase)) / 24;
                } else {
                    positionalValue = pieceTables[piece][tableSquare];
                }

                score += sign * (pieceValues[piece] + positionalValue);
                pieces &= pieces - 1;
            }
        }

        Color current = static_cast<Color>(color);

        score += sign * evaluatePawnStructure(board, current);
        score += sign * evaluateBishopPair(board, current);
        score += sign * evaluateRookFiles(board, current);
        score += sign * evaluateRookSeventhRank(board, current);
        score += sign * evaluateConnectedRooks(board, current);
        score += sign * evaluateRookOpenRank(board, current);
        score += sign * evaluateKnightOutposts(board, current);
        score += sign * evaluateKnightMobility(board, current);
    }

    return board.sideToMove == WHITE ? score : -score;
}

// MOVE ORDERING
void orderMoves(const Board& board, std::vector<Move>& moves) {
    Color side = board.sideToMove;
    Color enemy = side == WHITE ? BLACK : WHITE;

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

        bool quietMove = victimValue == 0 && !move.enPassant &&
                         move.promotion == PIECE_TYPE_NB;

        if (quietMove)
            score += historyHeuristic[side][move.from][move.to];

        return score;
    };

    std::stable_sort(moves.begin(), moves.end(),
        [&](const Move& a, const Move& b) {
            return moveScore(a) > moveScore(b);
        });
}

// QUIESCENCE SEARCH
int quiescenceSearch(Board& board, int alpha, int beta,
                     unsigned long long& nodes, int qDepth) {
    ++nodes;

    Color side = board.sideToMove;
    bool inCheck = isKingInCheck(board, side);

    int standPat = evaluatePosition(board);

    if (!inCheck) {
        if (standPat >= beta) return beta;
        alpha = std::max(alpha, standPat);
    }

    std::vector<Move> moves = generateLegalMoves(board, side);

    if (moves.empty()) {
        if (inCheck) return -100000 - qDepth;
        return 0;
    }

    if (qDepth >= 8) {
        if (!inCheck) return alpha;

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
            bool capture = false;

            Color enemy = side == WHITE ? BLACK : WHITE;

            for (int piece = 0; piece < PIECE_TYPE_NB; ++piece) {
                if (board.pieces[enemy][piece] & target)
                    capture = true;
            }

            if (move.enPassant || capture ||
                move.promotion != PIECE_TYPE_NB)
                captures.push_back(move);
        }

        moves = captures;
    }

    orderMoves(board, moves);

    for (const Move& move : moves) {
        Board child = board;

        if (!makeMove(child, move, side))
            continue;

        int score = -quiescenceSearch(
            child, -beta, -alpha, nodes, qDepth + 1);

        if (score >= beta)
            return beta;

        alpha = std::max(alpha, score);
    }

    return alpha;
}

// NEGAMAX + ALPHA-BETA + TT + HEURISTICS + LMR + PVS
static int negamaxInternal(Board& board, int depth, int alpha, int beta,
                           unsigned long long& nodes,
                           const Move* previousMove, int ply) {
    ++nodes;

    if (depth <= 0)
        return quiescenceSearch(board, alpha, beta, nodes, 0);

    const int originalAlpha = alpha;
    const int originalBeta = beta;

    const std::uint64_t key = computePositionKey(board);
    auto entry = transpositionTable.find(key);

    if (entry != transpositionTable.end() &&
        entry->second.depth >= depth) {
        const TTEntry& tt = entry->second;

        if (tt.flag == TT_EXACT) return tt.score;
        if (tt.flag == TT_LOWERBOUND && tt.score >= beta)
            return tt.score;
        if (tt.flag == TT_UPPERBOUND && tt.score <= alpha)
            return tt.score;
    }

    Color side = board.sideToMove;
    bool inCheck = isKingInCheck(board, side);

    std::vector<Move> moves = generateLegalMoves(board, side);

    if (moves.empty()) {
        if (inCheck) return -100000 - depth;
        return 0;
    }

    orderMoves(board, moves);

    if (entry != transpositionTable.end()) {
        const Move& ttMove = entry->second.bestMove;

        for (auto it = moves.begin(); it != moves.end(); ++it) {
            if (sameMove(*it, ttMove)) {
                std::iter_swap(moves.begin(), it);
                break;
            }
        }
    }

    // COUNTERMOVE + KILLER MOVE ORDERING
    std::stable_sort(moves.begin(), moves.end(),
        [&](const Move& a, const Move& b) {
            int scoreA = 0;
            int scoreB = 0;

            if (previousMove) {
                if (isCounterMove(side, *previousMove, a))
                    scoreA += 20000;

                if (isCounterMove(side, *previousMove, b))
                    scoreB += 20000;
            }

            if (isKillerMove(a, ply)) scoreA += 10000;
            if (isKillerMove(b, ply)) scoreB += 10000;

            return scoreA > scoreB;
        });

    int bestScore = std::numeric_limits<int>::min();
    Move bestMove = moves.front();
    int moveIndex = 0;

    for (const Move& move : moves) {
        Board child = board;

        if (!makeMove(child, move, side))
            continue;

        Color enemy = side == WHITE ? BLACK : WHITE;
        Bitboard target = Bitboard(1) << move.to;

        bool isCapture = move.enPassant;

        for (int p = 0; p < PIECE_TYPE_NB; ++p) {
            if (board.pieces[enemy][p] & target)
                isCapture = true;
        }

        bool quietMove = !isCapture &&
                         move.promotion == PIECE_TYPE_NB &&
                         !move.castling;

        bool killer = isKillerMove(move, ply);

        bool counter = previousMove &&
                       isCounterMove(side, *previousMove, move);

        int childDepth = depth - 1;
        int reduction = 0;

        bool givesCheck = isKingInCheck(child, child.sideToMove);

        // LATE MOVE REDUCTIONS
        if (depth >= 4 && moveIndex >= 3 && quietMove &&
            !inCheck && !givesCheck && !killer && !counter) {
            reduction = 1;

            if (depth >= 6 && moveIndex >= 8)
                reduction = 2;
        }

        reduction = std::min(
            reduction,
            std::max(0, childDepth - 1)
        );

        int score;

        // FIRST MOVE: FULL WINDOW
        if (moveIndex == 0) {
            score = -negamaxInternal(
                child,
                childDepth,
                -beta,
                -alpha,
                nodes,
                &move,
                ply + 1
            );
        }

        // REMAINING MOVES: PVS
        else {
            if (reduction > 0) {
                // Reduced-depth null-window search
                score = -negamaxInternal(
                    child,
                    childDepth - reduction,
                    -alpha - 1,
                    -alpha,
                    nodes,
                    &move,
                    ply + 1
                );

                // Re-search at full depth if promising
                if (score > alpha) {
                    score = -negamaxInternal(
                        child,
                        childDepth,
                        -alpha - 1,
                        -alpha,
                        nodes,
                        &move,
                        ply + 1
                    );
                }
            } else {
                // Normal null-window search
                score = -negamaxInternal(
                    child,
                    childDepth,
                    -alpha - 1,
                    -alpha,
                    nodes,
                    &move,
                    ply + 1
                );
            }

            // Full-window re-search when necessary
            if (score > alpha && score < beta) {
                score = -negamaxInternal(
                    child,
                    childDepth,
                    -beta,
                    -alpha,
                    nodes,
                    &move,
                    ply + 1
                );
            }
        }

        ++moveIndex;

        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }

        alpha = std::max(alpha, score);

        // BETA CUTOFF
        if (alpha >= beta) {
            if (quietMove) {
                storeKillerMove(move, ply);
                updateHistory(side, move, depth);

                if (previousMove)
                    storeCounterMove(side, *previousMove, move);
            }

            break;
        }
    }

    // TRANSPOSITION TABLE
    TTFlag flag = TT_EXACT;

    if (bestScore <= originalAlpha)
        flag = TT_UPPERBOUND;
    else if (bestScore >= originalBeta)
        flag = TT_LOWERBOUND;

    if (transpositionTable.size() > 500000)
        transpositionTable.clear();

    transpositionTable[key] = {
        key, depth, bestScore, flag, bestMove
    };

    return bestScore;
}

// PUBLIC NEGAMAX
int negamax(Board& board, int depth, int alpha, int beta,
            unsigned long long& nodes) {
    return negamaxInternal(
        board, depth, alpha, beta, nodes, nullptr, 0
    );
}

// ROOT SEARCH WITH ASPIRATION WINDOW + PVS
static SearchResult searchRootWindow(Board& board, int depth,
                                     int alpha, int beta) {
    SearchResult result{};

    result.score = std::numeric_limits<int>::min();
    result.depth = depth;
    result.nodes = 0;

    Color side = board.sideToMove;

    std::vector<Move> moves = generateLegalMoves(board, side);

    if (moves.empty()) {
        result.score =
            isKingInCheck(board, side) ? -100000 : 0;

        return result;
    }

    orderMoves(board, moves);

    std::uint64_t key = computePositionKey(board);
    auto entry = transpositionTable.find(key);

    if (entry != transpositionTable.end()) {
        const Move& ttMove = entry->second.bestMove;

        for (auto it = moves.begin(); it != moves.end(); ++it) {
            if (sameMove(*it, ttMove)) {
                std::iter_swap(moves.begin(), it);
                break;
            }
        }
    }

    int moveIndex = 0;

    for (const Move& move : moves) {
        Board child = board;

        if (!makeMove(child, move, side))
            continue;

        int score;

        // FIRST MOVE: FULL WINDOW
        if (moveIndex == 0) {
            score = -negamaxInternal(
                child,
                depth - 1,
                -beta,
                -alpha,
                result.nodes,
                &move,
                1
            );
        }

        // OTHER MOVES: NULL WINDOW
        else {
            score = -negamaxInternal(
                child,
                depth - 1,
                -alpha - 1,
                -alpha,
                result.nodes,
                &move,
                1
            );

            // FULL-WINDOW RE-SEARCH
            if (score > alpha && score < beta) {
                score = -negamaxInternal(
                    child,
                    depth - 1,
                    -beta,
                    -alpha,
                    result.nodes,
                    &move,
                    1
                );
            }
        }

        ++moveIndex;

        if (score > result.score) {
            result.score = score;
            result.bestMove = move;
        }

        alpha = std::max(alpha, score);

        if (alpha >= beta)
            break;
    }

    return result;
}

// FIND BEST MOVE (FULL WINDOW)
SearchResult findBestMove(Board& board, int depth) {
    constexpr int INF = 1000000;
    return searchRootWindow(board, depth, -INF, INF);
}

// ITERATIVE DEEPENING + ASPIRATION WINDOWS
SearchResult iterativeDeepening(Board& board, int maxDepth) {
    SearchResult result{};

    result.score = std::numeric_limits<int>::min();
    result.depth = 0;
    result.nodes = 0;

    if (maxDepth < 1)
        return result;

    constexpr int INF = 1000000;
    constexpr int INITIAL_WINDOW = 50;

    for (int depth = 1; depth <= maxDepth; ++depth) {
        SearchResult current{};

        if (depth == 1) {
            current = findBestMove(board, depth);
        } else {
            int window = INITIAL_WINDOW;
            unsigned long long retryNodes = 0;

            while (true) {
                int alpha = std::max(
                    -INF, result.score - window
                );

                int beta = std::min(
                    INF, result.score + window
                );

                SearchResult attempt =
                    searchRootWindow(board, depth, alpha, beta);

                retryNodes += attempt.nodes;
                current = attempt;
                current.nodes = retryNodes;

                bool failLow =
                    current.score <= alpha && alpha > -INF;

                bool failHigh =
                    current.score >= beta && beta < INF;

                if (!failLow && !failHigh)
                    break;

                window = std::min(INF, window * 2);
            }
        }

        result.nodes += current.nodes;
        result.bestMove = current.bestMove;
        result.score = current.score;
        result.depth = current.depth;
    }

    return result;
}

}

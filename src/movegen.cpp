
#include "board.h"
#include <vector>
#include <cstdlib>

namespace ACE {

void addPawnMove(
    std::vector<Move>& moves,
    int from,
    int to,
    Color color,
    bool enPassant = false
) {
    int promotionRank = (color == WHITE) ? 7 : 0;

    if (rankOf(to) == promotionRank) {
        moves.push_back({from, to, QUEEN, enPassant});
        moves.push_back({from, to, ROOK, enPassant});
        moves.push_back({from, to, BISHOP, enPassant});
        moves.push_back({from, to, KNIGHT, enPassant});
    } else {
        moves.push_back({from, to, PIECE_TYPE_NB, enPassant});
    }
}

std::vector<Move> generatePawnMoves(
    const Board& board,
    Color color
) {
    std::vector<Move> moves;

    Bitboard pawns = board.pieces[color][PAWN];
    Bitboard occupied = board.allOccupied();
    Color enemy = (color == WHITE) ? BLACK : WHITE;
    Bitboard enemies = board.occupied(enemy);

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
                        from, doubleTo, PIECE_TYPE_NB, false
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

        int ep = board.enPassantSquare;
        int expectedTargetRank = (color == WHITE) ? 5 : 2;
        int expectedPawnRank = (color == WHITE) ? 4 : 3;

        if (ep >= 0 && ep < 64 &&
            rankOf(ep) == expectedTargetRank &&
            rankOf(from) == expectedPawnRank &&
            !(occupied & bit(ep))) {

            int capturedPawnSquare = ep - direction;

            if (capturedPawnSquare >= 0 &&
                capturedPawnSquare < 64 &&
                (board.pieces[enemy][PAWN] &
                 bit(capturedPawnSquare))) {

                if (file > 0 && captureLeft == ep) {
                    addPawnMove(moves, from, ep, color, true);
                }

                if (file < 7 && captureRight == ep) {
                    addPawnMove(moves, from, ep, color, true);
                }
            }
        }
    }

    return moves;
}

std::vector<Move> generateKnightMoves(
    const Board& board,
    Color color
) {
    std::vector<Move> moves;

    Bitboard knights = board.pieces[color][KNIGHT];
    Bitboard ownPieces = board.occupied(color);

    const int offsets[8][2] = {
        {1, 2}, {2, 1}, {2, -1}, {1, -2},
        {-1, -2}, {-2, -1}, {-2, 1}, {-1, 2}
    };

    while (knights) {
        int from = __builtin_ctzll(knights);
        knights &= knights - 1;

        for (const auto& offset : offsets) {
            int file = fileOf(from) + offset[0];
            int rank = rankOf(from) + offset[1];

            if (file < 0 || file >= 8 ||
                rank < 0 || rank >= 8) {
                continue;
            }

            int to = rank * 8 + file;

            if (!(ownPieces & bit(to))) {
                moves.push_back({
                    from, to, PIECE_TYPE_NB, false
                });
            }
        }
    }

    return moves;
}

std::vector<Move> generateBishopMoves(
    const Board& board,
    Color color
) {
    std::vector<Move> moves;

    Bitboard bishops = board.pieces[color][BISHOP];
    Bitboard ownPieces = board.occupied(color);
    Bitboard occupied = board.allOccupied();

    const int directions[4][2] = {
        {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
    };

    while (bishops) {
        int from = __builtin_ctzll(bishops);
        bishops &= bishops - 1;

        for (const auto& direction : directions) {
            int file = fileOf(from) + direction[0];
            int rank = rankOf(from) + direction[1];

            while (file >= 0 && file < 8 &&
                   rank >= 0 && rank < 8) {

                int to = rank * 8 + file;

                if (ownPieces & bit(to)) break;

                moves.push_back({
                    from, to, PIECE_TYPE_NB, false
                });

                if (occupied & bit(to)) break;

                file += direction[0];
                rank += direction[1];
            }
        }
    }

    return moves;
}

std::vector<Move> generateRookMoves(
    const Board& board,
    Color color
) {
    std::vector<Move> moves;

    Bitboard rooks = board.pieces[color][ROOK];
    Bitboard ownPieces = board.occupied(color);
    Bitboard occupied = board.allOccupied();

    const int directions[4][2] = {
        {1, 0}, {-1, 0}, {0, 1}, {0, -1}
    };

    while (rooks) {
        int from = __builtin_ctzll(rooks);
        rooks &= rooks - 1;

        for (const auto& direction : directions) {
            int file = fileOf(from) + direction[0];
            int rank = rankOf(from) + direction[1];

            while (file >= 0 && file < 8 &&
                   rank >= 0 && rank < 8) {

                int to = rank * 8 + file;

                if (ownPieces & bit(to)) break;

                moves.push_back({
                    from, to, PIECE_TYPE_NB, false
                });

                if (occupied & bit(to)) break;

                file += direction[0];
                rank += direction[1];
            }
        }
    }

    return moves;
}

std::vector<Move> generateQueenMoves(
    const Board& board,
    Color color
) {
    std::vector<Move> moves;

    Bitboard queens = board.pieces[color][QUEEN];
    Bitboard ownPieces = board.occupied(color);
    Bitboard occupied = board.allOccupied();

    const int directions[8][2] = {
        {1, 0}, {-1, 0}, {0, 1}, {0, -1},
        {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
    };

    while (queens) {
        int from = __builtin_ctzll(queens);
        queens &= queens - 1;

        for (const auto& direction : directions) {
            int file = fileOf(from) + direction[0];
            int rank = rankOf(from) + direction[1];

            while (file >= 0 && file < 8 &&
                   rank >= 0 && rank < 8) {

                int to = rank * 8 + file;

                if (ownPieces & bit(to)) break;

                moves.push_back({
                    from, to, PIECE_TYPE_NB, false
                });

                if (occupied & bit(to)) break;

                file += direction[0];
                rank += direction[1];
            }
        }
    }

    return moves;
}

// KING MOVES + CASTLING
std::vector<Move> generateKingMoves(
    const Board& board,
    Color color
) {
    std::vector<Move> moves;

    Bitboard kings = board.pieces[color][KING];
    Bitboard ownPieces = board.occupied(color);

    const int directions[8][2] = {
        {1, 0}, {-1, 0}, {0, 1}, {0, -1},
        {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
    };

    while (kings) {
        int from = __builtin_ctzll(kings);
        kings &= kings - 1;

        // Gerakan normal raja
        for (const auto& direction : directions) {
            int file = fileOf(from) + direction[0];
            int rank = rankOf(from) + direction[1];

            if (file < 0 || file >= 8 ||
                rank < 0 || rank >= 8) {
                continue;
            }

            int to = rank * 8 + file;

            if (!(ownPieces & bit(to))) {
                moves.push_back({
                    from, to, PIECE_TYPE_NB, false
                });
            }
        }

        // CASTLING
        int homeRank = (color == WHITE) ? 0 : 7;
        int kingStart = homeRank * 8 + 4;

        if (from != kingStart) {
            continue;
        }

        bool kingSideRight =
            (color == WHITE)
            ? board.whiteKingSide
            : board.blackKingSide;

        int kingRookSquare = homeRank * 8 + 7;

        if (kingSideRight &&
            (board.pieces[color][ROOK] &
             bit(kingRookSquare)) &&
            !(board.allOccupied() &
              (bit(homeRank * 8 + 5) |
               bit(homeRank * 8 + 6)))) {

            moves.push_back({
                kingStart,
                homeRank * 8 + 6,
                PIECE_TYPE_NB,
                false,
                true
            });
        }

        bool queenSideRight =
            (color == WHITE)
            ? board.whiteQueenSide
            : board.blackQueenSide;

        int queenRookSquare = homeRank * 8;

        if (queenSideRight &&
            (board.pieces[color][ROOK] &
             bit(queenRookSquare)) &&
            !(board.allOccupied() &
              (bit(homeRank * 8 + 1) |
               bit(homeRank * 8 + 2) |
               bit(homeRank * 8 + 3)))) {

            moves.push_back({
                kingStart,
                homeRank * 8 + 2,
                PIECE_TYPE_NB,
                false,
                true
            });
        }
    }

    return moves;
}

// ATTACK DETECTION
bool isSquareAttacked(
    const Board& board,
    int square,
    Color byColor
) {
    if (square < 0 || square >= 64) return false;

    int targetFile = fileOf(square);
    int targetRank = rankOf(square);

    Bitboard pawns = board.pieces[byColor][PAWN];

    while (pawns) {
        int from = __builtin_ctzll(pawns);
        pawns &= pawns - 1;

        if (std::abs(fileOf(from) - targetFile) == 1 &&
            rankOf(from) - targetRank ==
            ((byColor == WHITE) ? -1 : 1)) {
            return true;
        }
    }

    Bitboard knights = board.pieces[byColor][KNIGHT];

    const int knightOffsets[8][2] = {
        {1, 2}, {2, 1}, {2, -1}, {1, -2},
        {-1, -2}, {-2, -1}, {-2, 1}, {-1, 2}
    };

    for (const auto& offset : knightOffsets) {
        int file = targetFile + offset[0];
        int rank = targetRank + offset[1];

        if (file < 0 || file >= 8 ||
            rank < 0 || rank >= 8) continue;

        if (knights & bit(rank * 8 + file)) return true;
    }

    Bitboard kings = board.pieces[byColor][KING];

    while (kings) {
        int from = __builtin_ctzll(kings);
        kings &= kings - 1;

        if (from != square &&
            std::abs(fileOf(from) - targetFile) <= 1 &&
            std::abs(rankOf(from) - targetRank) <= 1) {
            return true;
        }
    }

    const int directions[8][2] = {
        {1, 0}, {-1, 0}, {0, 1}, {0, -1},
        {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
    };

    Bitboard occupied = board.allOccupied();

    for (int i = 0; i < 8; ++i) {
        int file = targetFile + directions[i][0];
        int rank = targetRank + directions[i][1];

        while (file >= 0 && file < 8 &&
               rank >= 0 && rank < 8) {

            int current = rank * 8 + file;
            Bitboard currentBit = bit(current);

            if (occupied & currentBit) {
                bool diagonal = (i >= 4);

                if (board.pieces[byColor][QUEEN] & currentBit)
                    return true;

                if (diagonal &&
                    (board.pieces[byColor][BISHOP] & currentBit))
                    return true;

                if (!diagonal &&
                    (board.pieces[byColor][ROOK] & currentBit))
                    return true;

                break;
            }

            file += directions[i][0];
            rank += directions[i][1];
        }
    }

    return false;
}

// LEGAL MOVE GENERATION
std::vector<Move> generateLegalMoves(
    const Board& board,
    Color color
) {
    std::vector<Move> pseudoMoves;

    auto appendMoves = [&](std::vector<Move> pieceMoves) {
        pseudoMoves.insert(
            pseudoMoves.end(),
            pieceMoves.begin(),
            pieceMoves.end()
        );
    };

    appendMoves(generatePawnMoves(board, color));
    appendMoves(generateKnightMoves(board, color));
    appendMoves(generateBishopMoves(board, color));
    appendMoves(generateRookMoves(board, color));
    appendMoves(generateQueenMoves(board, color));
    appendMoves(generateKingMoves(board, color));

    std::vector<Move> legalMoves;

    Color enemy = (color == WHITE) ? BLACK : WHITE;

    for (const Move& move : pseudoMoves) {

        // Jangan izinkan menangkap raja lawan.
        if (board.pieces[enemy][KING] & bit(move.to)) {
            continue;
        }

        Board testBoard = board;

        if (!makeMove(testBoard, move, color)) {
            continue;
        }

        if (!isKingInCheck(testBoard, color)) {
            legalMoves.push_back(move);
        }
    }

    return legalMoves;
}

}

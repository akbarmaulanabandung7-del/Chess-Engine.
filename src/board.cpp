
#include <iostream>
#include <cstdlib>
#include "board.h"

namespace ACE {

bool isPathClear(
    const Board& board,
    int from,
    int to
) {
    int fileStep = 0;
    int rankStep = 0;

    int fileDiff = fileOf(to) - fileOf(from);
    int rankDiff = rankOf(to) - rankOf(from);

    if (fileDiff != 0)
        fileStep = (fileDiff > 0) ? 1 : -1;

    if (rankDiff != 0)
        rankStep = (rankDiff > 0) ? 1 : -1;

    int file = fileOf(from) + fileStep;
    int rank = rankOf(from) + rankStep;

    while (file != fileOf(to) ||
           rank != rankOf(to)) {

        int square = rank * 8 + file;

        if (board.allOccupied() & bit(square)) {
            return false;
        }

        file += fileStep;
        rank += rankStep;
    }

    return true;
}

void initializeBoard(Board& board) {
    board = Board{};

    // WHITE
    board.pieces[WHITE][ROOK] = bit(A1) | bit(H1);
    board.pieces[WHITE][KNIGHT] = bit(B1) | bit(G1);
    board.pieces[WHITE][BISHOP] = bit(C1) | bit(F1);
    board.pieces[WHITE][QUEEN] = bit(D1);
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[WHITE][PAWN] = 0x000000000000FF00ULL;

    // BLACK
    board.pieces[BLACK][ROOK] = bit(A8) | bit(H8);
    board.pieces[BLACK][KNIGHT] = bit(B8) | bit(G8);
    board.pieces[BLACK][BISHOP] = bit(C8) | bit(F8);
    board.pieces[BLACK][QUEEN] = bit(D8);
    board.pieces[BLACK][KING] = bit(E8);
    board.pieces[BLACK][PAWN] = 0x00FF000000000000ULL;
}

void printBoard(const Board& board) {
    const char symbols[COLOR_NB][PIECE_TYPE_NB] = {
        {'P', 'N', 'B', 'R', 'Q', 'K'},
        {'p', 'n', 'b', 'r', 'q', 'k'}
    };

    std::cout << "\n";

    for (int rank = 7; rank >= 0; --rank) {
        std::cout << rank + 1 << "  ";

        for (int file = 0; file < 8; ++file) {
            int square = rank * 8 + file;
            char symbol = '.';

            for (int color = 0; color < COLOR_NB; ++color) {
                for (int piece = 0; piece < PIECE_TYPE_NB; ++piece) {
                    if (board.pieces[color][piece] & bit(square)) {
                        symbol = symbols[color][piece];
                    }
                }
            }

            std::cout << symbol << " ";
        }

        std::cout << "\n";
    }

    std::cout << "   a b c d e f g h\n\n";
}

bool makeMove(Board& board, Move move, Color color) {
    if (move.from < 0 || move.from >= 64 ||
        move.to < 0 || move.to >= 64 ||
        move.from == move.to) {
        return false;
    }

    if (color != WHITE && color != BLACK) {
        return false;
    }

    if (move.promotion != PIECE_TYPE_NB &&
        move.promotion != QUEEN &&
        move.promotion != ROOK &&
        move.promotion != BISHOP &&
        move.promotion != KNIGHT) {
        return false;
    }

    Bitboard fromBit = bit(move.from);
    Bitboard toBit = bit(move.to);

    int movingPiece = -1;

    for (int piece = 0; piece < PIECE_TYPE_NB; ++piece) {
        if (board.pieces[color][piece] & fromBit) {
            movingPiece = piece;
            break;
        }
    }

    if (movingPiece == -1) {
        return false;
    }

    Color enemy = (color == WHITE) ? BLACK : WHITE;

    if (board.occupied(color) & toBit) {
        return false;
    }

    // Raja lawan tidak boleh ditangkap.
    if (board.pieces[enemy][KING] & toBit) {
        return false;
    }

    int fromFile = fileOf(move.from);
    int fromRank = rankOf(move.from);
    int toFile = fileOf(move.to);
    int toRank = rankOf(move.to);

    int fileDiff = std::abs(toFile - fromFile);
    int rankDiff = std::abs(toRank - fromRank);

    int capturedSquare = move.to;
    int capturedPiece = -1;

    // Validasi gerakan berdasarkan jenis bidak.
    switch (movingPiece) {

        case PAWN: {
            int direction = (color == WHITE) ? 1 : -1;
            int startRank = (color == WHITE) ? 1 : 6;
            int promotionRank = (color == WHITE) ? 7 : 0;

            bool forwardOne =
                fileDiff == 0 &&
                toRank - fromRank == direction;

            bool forwardTwo =
                fileDiff == 0 &&
                fromRank == startRank &&
                toRank - fromRank == direction * 2;

            bool diagonalCapture =
                fileDiff == 1 &&
                toRank - fromRank == direction;

            if (move.enPassant) {
                if (!diagonalCapture ||
                    move.to != board.enPassantSquare ||
                    (board.allOccupied() & toBit)) {
                    return false;
                }

                capturedSquare =
                    move.to - direction * 8;

                if (!(board.pieces[enemy][PAWN] &
                      bit(capturedSquare))) {
                    return false;
                }
            } else if (forwardOne) {
                if (board.allOccupied() & toBit) {
                    return false;
                }
            } else if (forwardTwo) {
                int middle = move.from + direction * 8;

                if ((board.allOccupied() & bit(middle)) ||
                    (board.allOccupied() & toBit)) {
                    return false;
                }
            } else if (diagonalCapture) {
                if (!(board.occupied(enemy) & toBit)) {
                    return false;
                }
            } else {
                return false;
            }

            bool reachingPromotion =
                toRank == promotionRank;

            if (reachingPromotion) {
                if (move.promotion == PIECE_TYPE_NB) {
                    return false;
                }
            } else if (move.promotion != PIECE_TYPE_NB) {
                return false;
            }

            break;
        }

        case KNIGHT:
            if (!((fileDiff == 1 && rankDiff == 2) ||
                  (fileDiff == 2 && rankDiff == 1)) ||
                move.promotion != PIECE_TYPE_NB ||
                move.enPassant) {
                return false;
            }
            break;

        case BISHOP:
            if (fileDiff != rankDiff ||
                move.promotion != PIECE_TYPE_NB ||
                move.enPassant ||
                !isPathClear(board, move.from, move.to)) {
                return false;
            }
            break;

        case ROOK:
            if (!((fileDiff == 0) != (rankDiff == 0)) ||
                move.promotion != PIECE_TYPE_NB ||
                move.enPassant ||
                !isPathClear(board, move.from, move.to)) {
                return false;
            }
            break;

        case QUEEN:
            if (!((fileDiff == 0 || rankDiff == 0) ||
                  fileDiff == rankDiff) ||
                (fileDiff == 0 && rankDiff == 0) ||
                move.promotion != PIECE_TYPE_NB ||
                move.enPassant ||
                !isPathClear(board, move.from, move.to)) {
                return false;
            }
            break;

        case KING:
            if (fileDiff > 1 ||
                rankDiff > 1 ||
                move.promotion != PIECE_TYPE_NB ||
                move.enPassant) {
                return false;
            }
            break;

        default:
            return false;
    }

    // Cari bidak lawan yang ditangkap.
    for (int piece = 0; piece < PIECE_TYPE_NB; ++piece) {
        if (board.pieces[enemy][piece] &
            bit(capturedSquare)) {
            capturedPiece = piece;
            break;
        }
    }

    if (move.enPassant && capturedPiece != PAWN) {
        return false;
    }

    // Terapkan perubahan pada salinan board.
    Board nextBoard = board;

    if (capturedPiece != -1) {
        nextBoard.pieces[enemy][capturedPiece] &=
            ~bit(capturedSquare);
    }

    nextBoard.pieces[color][movingPiece] &= ~fromBit;

    if (move.promotion != PIECE_TYPE_NB) {
        nextBoard.pieces[color][move.promotion] |= toBit;
    } else {
        nextBoard.pieces[color][movingPiece] |= toBit;
    }

    // Perbarui en passant.
    nextBoard.enPassantSquare = -1;

    if (movingPiece == PAWN &&
        std::abs(move.to - move.from) == 16) {
        nextBoard.enPassantSquare =
            (move.from + move.to) / 2;
    }

    // Raja sendiri tidak boleh dibiarkan dalam kondisi check.
    if (isKingInCheck(nextBoard, color)) {
        return false;
    }

    board = nextBoard;

    return true;
}

// KING CHECK DETECTION
bool isKingInCheck(
    const Board& board,
    Color color
) {
    Bitboard king = board.pieces[color][KING];

    if (king == 0 || (king & (king - 1)) != 0) {
        return false;
    }

    int kingSquare = __builtin_ctzll(king);

    Color enemy = (color == WHITE) ? BLACK : WHITE;

    return isSquareAttacked(
        board,
        kingSquare,
        enemy
    );
}

// CHECKMATE DETECTION
bool isCheckmate(
    const Board& board,
    Color color
) {
    if (!isKingInCheck(board, color)) {
        return false;
    }

    return generateLegalMoves(board, color).empty();
}

// STALEMATE DETECTION
bool isStalemate(
    const Board& board,
    Color color
) {
    if (isKingInCheck(board, color)) {
        return false;
    }

    return generateLegalMoves(board, color).empty();
}

}

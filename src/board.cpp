
#include <iostream>
#include <cstdlib>
#include <sstream>
#include <string>
#include "board.h"

namespace ACE {

bool isPathClear(const Board& board, int from, int to) {
    int fileDiff = fileOf(to) - fileOf(from);
    int rankDiff = rankOf(to) - rankOf(from);

    int fileStep = (fileDiff > 0) - (fileDiff < 0);
    int rankStep = (rankDiff > 0) - (rankDiff < 0);

    int file = fileOf(from) + fileStep;
    int rank = rankOf(from) + rankStep;

    while (file != fileOf(to) || rank != rankOf(to)) {
        int square = rank * 8 + file;

        if (board.allOccupied() & bit(square))
            return false;

        file += fileStep;
        rank += rankStep;
    }

    return true;
}

char pieceToChar(PieceType piece, Color color) {
    const char symbols[PIECE_TYPE_NB] = {
        'p', 'n', 'b', 'r', 'q', 'k'
    };

    char result = symbols[piece];

    if (color == WHITE)
        result = static_cast<char>(result - 'a' + 'A');

    return result;
}

bool charToPiece(char symbol, PieceType& piece, Color& color) {
    if (symbol >= 'A' && symbol <= 'Z') {
        color = WHITE;
        symbol = static_cast<char>(symbol - 'A' + 'a');
    } else if (symbol >= 'a' && symbol <= 'z') {
        color = BLACK;
    } else {
        return false;
    }

    switch (symbol) {
        case 'p': piece = PAWN; break;
        case 'n': piece = KNIGHT; break;
        case 'b': piece = BISHOP; break;
        case 'r': piece = ROOK; break;
        case 'q': piece = QUEEN; break;
        case 'k': piece = KING; break;
        default: return false;
    }

    return true;
}

void initializeBoard(Board& board) {
    board = Board{};

    board.pieces[WHITE][ROOK] = bit(A1) | bit(H1);
    board.pieces[WHITE][KNIGHT] = bit(B1) | bit(G1);
    board.pieces[WHITE][BISHOP] = bit(C1) | bit(F1);
    board.pieces[WHITE][QUEEN] = bit(D1);
    board.pieces[WHITE][KING] = bit(E1);
    board.pieces[WHITE][PAWN] = 0x000000000000FF00ULL;

    board.pieces[BLACK][ROOK] = bit(A8) | bit(H8);
    board.pieces[BLACK][KNIGHT] = bit(B8) | bit(G8);
    board.pieces[BLACK][BISHOP] = bit(C8) | bit(F8);
    board.pieces[BLACK][QUEEN] = bit(D8);
    board.pieces[BLACK][KING] = bit(E8);
    board.pieces[BLACK][PAWN] = 0x00FF000000000000ULL;

    board.sideToMove = WHITE;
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
                    if (board.pieces[color][piece] & bit(square))
                        symbol = symbols[color][piece];
                }
            }

            std::cout << symbol << " ";
        }

        std::cout << "\n";
    }

    std::cout << "   a b c d e f g h\n\n";
}

bool loadFEN(Board& board, const std::string& fen) {
    std::istringstream input(fen);

    std::string placement;
    std::string activeColor;
    std::string castling;
    std::string enPassant;
    std::string halfmove;
    std::string fullmove;
    std::string extra;

    if (!(input >> placement >> activeColor >> castling
                 >> enPassant >> halfmove >> fullmove))
        return false;

    if (input >> extra)
        return false;

    Board temp{};

    // PIECE PLACEMENT
    int rank = 7;
    int file = 0;

    for (char symbol : placement) {
        if (symbol == '/') {
            if (file != 8 || rank == 0)
                return false;

            --rank;
            file = 0;
            continue;
        }

        if (symbol >= '1' && symbol <= '8') {
            file += symbol - '0';

            if (file > 8)
                return false;

            continue;
        }

        PieceType piece;
        Color color;

        if (!charToPiece(symbol, piece, color))
            return false;

        if (file >= 8)
            return false;

        int square = rank * 8 + file;

        temp.pieces[color][piece] |= bit(square);
        ++file;
    }

    if (rank != 0 || file != 8)
        return false;

    // KING VALIDATION
    if (__builtin_popcountll(temp.pieces[WHITE][KING]) != 1 ||
        __builtin_popcountll(temp.pieces[BLACK][KING]) != 1)
        return false;

    // ACTIVE COLOR
    if (activeColor == "w") {
        temp.sideToMove = WHITE;
    } else if (activeColor == "b") {
        temp.sideToMove = BLACK;
    } else {
        return false;
    }

    // CASTLING RIGHTS
    temp.whiteKingSide = false;
    temp.whiteQueenSide = false;
    temp.blackKingSide = false;
    temp.blackQueenSide = false;

    if (castling != "-") {
        for (char right : castling) {
            switch (right) {
                case 'K':
                    if (temp.whiteKingSide)
                        return false;
                    temp.whiteKingSide = true;
                    break;

                case 'Q':
                    if (temp.whiteQueenSide)
                        return false;
                    temp.whiteQueenSide = true;
                    break;

                case 'k':
                    if (temp.blackKingSide)
                        return false;
                    temp.blackKingSide = true;
                    break;

                case 'q':
                    if (temp.blackQueenSide)
                        return false;
                    temp.blackQueenSide = true;
                    break;

                default:
                    return false;
            }
        }
    }

    // EN PASSANT SQUARE
    temp.enPassantSquare = -1;

    if (enPassant != "-") {
        if (enPassant.size() != 2 ||
            enPassant[0] < 'a' || enPassant[0] > 'h' ||
            (enPassant[1] != '3' && enPassant[1] != '6'))
            return false;

        int epFile = enPassant[0] - 'a';
        int epRank = enPassant[1] - '1';

        if ((temp.sideToMove == WHITE && epRank != 5) ||
            (temp.sideToMove == BLACK && epRank != 2))
            return false;

        temp.enPassantSquare = epRank * 8 + epFile;
    }

    // HALFmove CLOCK
    try {
        std::size_t used = 0;
        int value = std::stoi(halfmove, &used);

        if (used != halfmove.size() || value < 0)
            return false;

        temp.halfmoveClock = value;
    } catch (...) {
        return false;
    }

    // FULLMOVE NUMBER
    try {
        std::size_t used = 0;
        int value = std::stoi(fullmove, &used);

        if (used != fullmove.size() || value < 1)
            return false;

        temp.fullmoveNumber = value;
    } catch (...) {
        return false;
    }

    board = temp;
    return true;
}

std::string generateFEN(const Board& board, Color sideToMove) {
    std::ostringstream output;

    // PIECE PLACEMENT
    for (int rank = 7; rank >= 0; --rank) {
        int emptyCount = 0;

        for (int file = 0; file < 8; ++file) {
            int square = rank * 8 + file;
            bool found = false;

            for (int color = 0; color < COLOR_NB; ++color) {
                for (int piece = 0; piece < PIECE_TYPE_NB; ++piece) {
                    if (board.pieces[color][piece] & bit(square)) {
                        if (emptyCount > 0) {
                            output << emptyCount;
                            emptyCount = 0;
                        }

                        output << pieceToChar(
                            static_cast<PieceType>(piece),
                            static_cast<Color>(color)
                        );

                        found = true;
                        break;
                    }
                }

                if (found)
                    break;
            }

            if (!found)
                ++emptyCount;
        }

        if (emptyCount > 0)
            output << emptyCount;

        if (rank > 0)
            output << '/';
    }

    // ACTIVE COLOR
    output << ' ' << (sideToMove == WHITE ? 'w' : 'b');

    // CASTLING RIGHTS
    output << ' ';

    bool hasRights = false;

    if (board.whiteKingSide) {
        output << 'K';
        hasRights = true;
    }

    if (board.whiteQueenSide) {
        output << 'Q';
        hasRights = true;
    }

    if (board.blackKingSide) {
        output << 'k';
        hasRights = true;
    }

    if (board.blackQueenSide) {
        output << 'q';
        hasRights = true;
    }

    if (!hasRights)
        output << '-';

    // EN PASSANT
    output << ' ';

    if (board.enPassantSquare == -1) {
        output << '-';
    } else {
        output << static_cast<char>(
            'a' + fileOf(board.enPassantSquare)
        );

        output << static_cast<char>(
            '1' + rankOf(board.enPassantSquare)
        );
    }

    // MOVE COUNTERS
    output << ' '
           << board.halfmoveClock
           << ' '
           << board.fullmoveNumber;

    return output.str();
}

bool makeMove(Board& board, Move move, Color color) {
    if (move.from < 0 || move.from >= 64 ||
        move.to < 0 || move.to >= 64 ||
        move.from == move.to)
        return false;

    if (color != WHITE && color != BLACK)
        return false;

    if (move.promotion != PIECE_TYPE_NB &&
        move.promotion != QUEEN &&
        move.promotion != ROOK &&
        move.promotion != BISHOP &&
        move.promotion != KNIGHT)
        return false;

    Bitboard fromBit = bit(move.from);
    Bitboard toBit = bit(move.to);

    int movingPiece = -1;

    for (int piece = 0; piece < PIECE_TYPE_NB; ++piece) {
        if (board.pieces[color][piece] & fromBit) {
            movingPiece = piece;
            break;
        }
    }

    if (movingPiece == -1)
        return false;

    Color enemy = (color == WHITE) ? BLACK : WHITE;

    if (board.occupied(color) & toBit)
        return false;

    if (board.pieces[enemy][KING] & toBit)
        return false;

    int fromFile = fileOf(move.from);
    int fromRank = rankOf(move.from);
    int toFile = fileOf(move.to);
    int toRank = rankOf(move.to);

    int fileDiff = std::abs(toFile - fromFile);
    int rankDiff = std::abs(toRank - fromRank);

    int capturedSquare = move.to;
    int capturedPiece = -1;

    // CASTLING
    if (move.castling) {
        if (movingPiece != KING ||
            move.promotion != PIECE_TYPE_NB ||
            move.enPassant)
            return false;

        int homeRank = (color == WHITE) ? 0 : 7;
        int kingStart = homeRank * 8 + 4;

        if (move.from != kingStart)
            return false;

        bool kingSide = (move.to == homeRank * 8 + 6);
        bool queenSide = (move.to == homeRank * 8 + 2);

        if (!kingSide && !queenSide)
            return false;

        bool rights = color == WHITE
            ? (kingSide ? board.whiteKingSide : board.whiteQueenSide)
            : (kingSide ? board.blackKingSide : board.blackQueenSide);

        if (!rights)
            return false;

        int rookFrom = homeRank * 8 + (kingSide ? 7 : 0);
        int rookTo = homeRank * 8 + (kingSide ? 5 : 3);

        if (!(board.pieces[color][ROOK] & bit(rookFrom)))
            return false;

        if (kingSide) {
            if (board.allOccupied() &
                (bit(homeRank * 8 + 5) | bit(homeRank * 8 + 6)))
                return false;
        } else {
            if (board.allOccupied() &
                (bit(homeRank * 8 + 1) |
                 bit(homeRank * 8 + 2) |
                 bit(homeRank * 8 + 3)))
                return false;
        }

        if (isKingInCheck(board, color))
            return false;

        Board transitBoard = board;
        transitBoard.pieces[color][KING] &= ~bit(kingStart);
        transitBoard.pieces[color][KING] |=
            bit(homeRank * 8 + (kingSide ? 5 : 3));

        if (isKingInCheck(transitBoard, color))
            return false;

        Board nextBoard = board;

        nextBoard.pieces[color][KING] &= ~bit(kingStart);
        nextBoard.pieces[color][KING] |= bit(move.to);

        nextBoard.pieces[color][ROOK] &= ~bit(rookFrom);
        nextBoard.pieces[color][ROOK] |= bit(rookTo);

        if (color == WHITE) {
            nextBoard.whiteKingSide = false;
            nextBoard.whiteQueenSide = false;
        } else {
            nextBoard.blackKingSide = false;
            nextBoard.blackQueenSide = false;
        }

        nextBoard.enPassantSquare = -1;
        nextBoard.halfmoveClock++;
        if (color == BLACK)
            nextBoard.fullmoveNumber++;

        nextBoard.sideToMove = enemy;

        if (isKingInCheck(nextBoard, color))
            return false;

        board = nextBoard;
        return true;
    }

    // PIECE MOVEMENT VALIDATION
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
                    (board.allOccupied() & toBit))
                    return false;

                capturedSquare = move.to - direction * 8;

                if (!(board.pieces[enemy][PAWN] & bit(capturedSquare)))
                    return false;
            } else if (forwardOne) {
                if (board.allOccupied() & toBit)
                    return false;
            } else if (forwardTwo) {
                int middle = move.from + direction * 8;

                if ((board.allOccupied() & bit(middle)) ||
                    (board.allOccupied() & toBit))
                    return false;
            } else if (diagonalCapture) {
                if (!(board.occupied(enemy) & toBit))
                    return false;
            } else {
                return false;
            }

            bool reachingPromotion = toRank == promotionRank;

            if (reachingPromotion) {
                if (move.promotion == PIECE_TYPE_NB)
                    return false;
            } else if (move.promotion != PIECE_TYPE_NB) {
                return false;
            }

            break;
        }

        case KNIGHT:
            if (!((fileDiff == 1 && rankDiff == 2) ||
                  (fileDiff == 2 && rankDiff == 1)) ||
                move.promotion != PIECE_TYPE_NB ||
                move.enPassant)
                return false;
            break;

        case BISHOP:
            if (fileDiff != rankDiff ||
                move.promotion != PIECE_TYPE_NB ||
                move.enPassant ||
                !isPathClear(board, move.from, move.to))
                return false;
            break;

        case ROOK:
            if (!((fileDiff == 0) != (rankDiff == 0)) ||
                move.promotion != PIECE_TYPE_NB ||
                move.enPassant ||
                !isPathClear(board, move.from, move.to))
                return false;
            break;

        case QUEEN:
            if (!((fileDiff == 0 || rankDiff == 0) ||
                  fileDiff == rankDiff) ||
                (fileDiff == 0 && rankDiff == 0) ||
                move.promotion != PIECE_TYPE_NB ||
                move.enPassant ||
                !isPathClear(board, move.from, move.to))
                return false;
            break;

        case KING:
            if (fileDiff > 1 ||
                rankDiff > 1 ||
                move.promotion != PIECE_TYPE_NB ||
                move.enPassant)
                return false;
            break;

        default:
            return false;
    }

    for (int piece = 0; piece < PIECE_TYPE_NB; ++piece) {
        if (board.pieces[enemy][piece] & bit(capturedSquare)) {
            capturedPiece = piece;
            break;
        }
    }

    if (move.enPassant && capturedPiece != PAWN)
        return false;

    Board nextBoard = board;

    if (capturedPiece != -1)
        nextBoard.pieces[enemy][capturedPiece] &= ~bit(capturedSquare);

    nextBoard.pieces[color][movingPiece] &= ~fromBit;

    if (move.promotion != PIECE_TYPE_NB)
        nextBoard.pieces[color][move.promotion] |= toBit;
    else
        nextBoard.pieces[color][movingPiece] |= toBit;

    nextBoard.enPassantSquare = -1;

    if (movingPiece == PAWN &&
        std::abs(move.to - move.from) == 16) {
        nextBoard.enPassantSquare = (move.from + move.to) / 2;
    }

    // UPDATE CASTLING RIGHTS
    if (movingPiece == KING) {
        if (color == WHITE) {
            nextBoard.whiteKingSide = false;
            nextBoard.whiteQueenSide = false;
        } else {
            nextBoard.blackKingSide = false;
            nextBoard.blackQueenSide = false;
        }
    }

    if (movingPiece == ROOK) {
        if (color == WHITE) {
            if (move.from == A1)
                nextBoard.whiteQueenSide = false;
            if (move.from == H1)
                nextBoard.whiteKingSide = false;
        } else {
            if (move.from == A8)
                nextBoard.blackQueenSide = false;
            if (move.from == H8)
                nextBoard.blackKingSide = false;
        }
    }

    if (capturedPiece == ROOK) {
        if (enemy == WHITE) {
            if (capturedSquare == A1)
                nextBoard.whiteQueenSide = false;
            if (capturedSquare == H1)
                nextBoard.whiteKingSide = false;
        } else {
            if (capturedSquare == A8)
                nextBoard.blackQueenSide = false;
            if (capturedSquare == H8)
                nextBoard.blackKingSide = false;
        }
    }

    // UPDATE MOVE COUNTERS
    if (movingPiece == PAWN || capturedPiece != -1)
        nextBoard.halfmoveClock = 0;
    else
        nextBoard.halfmoveClock++;

    if (color == BLACK)
        nextBoard.fullmoveNumber++;

    nextBoard.sideToMove = enemy;

    if (isKingInCheck(nextBoard, color))
        return false;

    board = nextBoard;
    return true;
}

bool isKingInCheck(const Board& board, Color color) {
    Bitboard king = board.pieces[color][KING];

    if (king == 0 || (king & (king - 1)) != 0)
        return false;

    int kingSquare = __builtin_ctzll(king);
    Color enemy = (color == WHITE) ? BLACK : WHITE;

    return isSquareAttacked(board, kingSquare, enemy);
}

bool isCheckmate(const Board& board, Color color) {
    if (!isKingInCheck(board, color))
        return false;

    return generateLegalMoves(board, color).empty();
}

bool isStalemate(const Board& board, Color color) {
    if (isKingInCheck(board, color))
        return false;

    return generateLegalMoves(board, color).empty();
}

}

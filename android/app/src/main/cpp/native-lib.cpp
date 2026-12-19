#include <jni.h>
#include <string>
#include <vector>

#include "board.h"
#include "search.h"

using namespace ACE;


static char pieceLetter(PieceType piece) {
    switch (piece) {
        case KNIGHT: return 'N';
        case BISHOP: return 'B';
        case ROOK:   return 'R';
        case QUEEN:  return 'Q';
        case KING:   return 'K';
        default:     return '\0';
    }
}

static std::string squareName(int square) {
    std::string name;
    name += char('a' + square % 8);
    name += char('1' + square / 8);
    return name;
}

static PieceType pieceAt(const Board& board, Color color, int square) {
    for (int p = PAWN; p < PIECE_TYPE_NB; ++p) {
        if (board.pieces[color][p] & bit(square)) {
            return static_cast<PieceType>(p);
        }
    }
    return PIECE_TYPE_NB;
}

static std::string moveToUCI(const Move& move) {
    std::string result;

    result += char('a' + move.from % 8);
    result += char('1' + move.from / 8);
    result += char('a' + move.to % 8);
    result += char('1' + move.to / 8);

    if (move.promotion != PIECE_TYPE_NB) {
        switch (move.promotion) {
            case QUEEN:  result += 'q'; break;
            case ROOK:   result += 'r'; break;
            case BISHOP: result += 'b'; break;
            case KNIGHT: result += 'n'; break;
            default: break;
        }
    }

    return result;
}


static std::string moveToSAN(const Board& board, const Move& move) {
    Color us = board.sideToMove;
    Color them = us == WHITE ? BLACK : WHITE;

    PieceType piece = pieceAt(board, us, move.from);
    bool capture = (board.occupied(them) & bit(move.to)) || move.enPassant;

    std::string san;

    if (move.castling) {
        san = move.to > move.from ? "O-O" : "O-O-O";
    } else {
        if (piece != PAWN) {
            san += pieceLetter(piece);

            auto alternatives = generateLegalMoves(board, us);
            bool sameFile = false;
            bool sameRank = false;
            bool ambiguous = false;

            for (const auto& other : alternatives) {
                if (other.from == move.from ||
                    other.to != move.to ||
                    pieceAt(board, us, other.from) != piece) {
                    continue;
                }

                ambiguous = true;
                if (other.from % 8 == move.from % 8) sameFile = true;
                if (other.from / 8 == move.from / 8) sameRank = true;
            }

            if (ambiguous) {
                if (!sameFile) {
                    san += char('a' + move.from % 8);
                } else if (!sameRank) {
                    san += char('1' + move.from / 8);
                } else {
                    san += squareName(move.from);
                }
            }
        } else if (capture) {
            san += char('a' + move.from % 8);
        }

        if (capture) san += 'x';

        san += squareName(move.to);

        if (move.promotion != PIECE_TYPE_NB) {
            san += '=';
            san += pieceLetter(move.promotion);
        }
    }

    Board next = board;
    if (makeMove(next, move, us) &&
        isKingInCheck(next, next.sideToMove)) {
        san += isCheckmate(next, next.sideToMove) ? '#' : '+';
    }

    return san;
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_akbar_chessengine_MainActivity_nativeGetEngineName(
    JNIEnv* env, jobject
) {
    return env->NewStringUTF("Chess Engine");
}

extern "C"
JNIEXPORT jobjectArray JNICALL
Java_com_akbar_chessengine_MainActivity_nativeGetLegalMoves(
    JNIEnv* env, jobject, jstring fenString
) {
    if (fenString == nullptr) return nullptr;

    const char* rawFen = env->GetStringUTFChars(fenString, nullptr);
    if (rawFen == nullptr) return nullptr;

    std::string fen(rawFen);
    env->ReleaseStringUTFChars(fenString, rawFen);

    Board board;
    if (!loadFEN(board, fen)) return nullptr;

    auto moves = generateLegalMoves(board, board.sideToMove);

    jclass stringClass = env->FindClass("java/lang/String");
    if (stringClass == nullptr) return nullptr;

    jobjectArray result = env->NewObjectArray(
        static_cast<jsize>(moves.size()),
        stringClass,
        nullptr
    );

    if (result == nullptr) return nullptr;

    for (jsize i = 0; i < static_cast<jsize>(moves.size()); ++i) {
        std::string uci = moveToUCI(moves[i]);
        jstring item = env->NewStringUTF(uci.c_str());

        if (item == nullptr) return nullptr;

        env->SetObjectArrayElement(result, i, item);
        env->DeleteLocalRef(item);
    }

    return result;
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_akbar_chessengine_MainActivity_nativeMakeMove(
    JNIEnv* env, jobject, jstring fenString, jstring moveString
) {
    if (fenString == nullptr || moveString == nullptr) {
        return env->NewStringUTF("ERROR:NULL_INPUT");
    }

    const char* rawFen = env->GetStringUTFChars(fenString, nullptr);
    if (rawFen == nullptr) return env->NewStringUTF("ERROR:JNI");

    std::string fen(rawFen);
    env->ReleaseStringUTFChars(fenString, rawFen);

    const char* rawMove = env->GetStringUTFChars(moveString, nullptr);
    if (rawMove == nullptr) return env->NewStringUTF("ERROR:JNI");

    std::string uci(rawMove);
    env->ReleaseStringUTFChars(moveString, rawMove);

    Board board;
    if (!loadFEN(board, fen)) {
        return env->NewStringUTF("ERROR:INVALID_FEN");
    }

    auto moves = generateLegalMoves(board, board.sideToMove);

    bool found = false;

    for (const auto& move : moves) {
        if (moveToUCI(move) == uci) {
            if (!makeMove(board, move, board.sideToMove)) {
                return env->NewStringUTF("ERROR:ILLEGAL_MOVE");
            }

            found = true;
            break;
        }
    }

    if (!found) {
        return env->NewStringUTF("ERROR:ILLEGAL_MOVE");
    }

    std::string newFen = generateFEN(board, board.sideToMove);
    return env->NewStringUTF(newFen.c_str());
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_akbar_chessengine_MainActivity_nativeFindBestMove(
    JNIEnv* env, jobject, jstring fenString, jint depth
) {
    if (fenString == nullptr) {
        return env->NewStringUTF("ERROR:NULL_FEN");
    }

    const char* rawFen = env->GetStringUTFChars(fenString, nullptr);
    if (rawFen == nullptr) {
        return env->NewStringUTF("ERROR:JNI");
    }

    std::string fen(rawFen);
    env->ReleaseStringUTFChars(fenString, rawFen);

    Board board;
    if (!loadFEN(board, fen)) {
        return env->NewStringUTF("ERROR:INVALID_FEN");
    }

    auto legalMoves = generateLegalMoves(board, board.sideToMove);
    if (legalMoves.empty()) {
        return env->NewStringUTF("0000");
    }

    int searchDepth = depth;
    if (searchDepth < 1) searchDepth = 1;
    if (searchDepth > 12) searchDepth = 12;

    SearchResult result = iterativeDeepening(board, searchDepth);

    for (const auto& move : legalMoves) {
        if (move.from == result.bestMove.from &&
            move.to == result.bestMove.to &&
            move.promotion == result.bestMove.promotion) {
            return env->NewStringUTF(moveToUCI(result.bestMove).c_str());
        }
    }

    return env->NewStringUTF("0000");
}


extern "C"
JNIEXPORT jstring JNICALL
Java_com_akbar_chessengine_MainActivity_nativeMoveToSAN(
    JNIEnv* env, jobject, jstring fenString, jstring moveString
) {
    if (fenString == nullptr || moveString == nullptr) {
        return env->NewStringUTF("ERROR:NULL_INPUT");
    }

    const char* rawFen = env->GetStringUTFChars(fenString, nullptr);
    if (rawFen == nullptr) return env->NewStringUTF("ERROR:JNI");

    std::string fen(rawFen);
    env->ReleaseStringUTFChars(fenString, rawFen);

    const char* rawMove = env->GetStringUTFChars(moveString, nullptr);
    if (rawMove == nullptr) return env->NewStringUTF("ERROR:JNI");

    std::string uci(rawMove);
    env->ReleaseStringUTFChars(moveString, rawMove);

    Board board;
    if (!loadFEN(board, fen)) {
        return env->NewStringUTF("ERROR:INVALID_FEN");
    }

    auto moves = generateLegalMoves(board, board.sideToMove);

    for (const auto& move : moves) {
        if (moveToUCI(move) == uci) {
            std::string san = moveToSAN(board, move);
            return env->NewStringUTF(san.c_str());
        }
    }

    return env->NewStringUTF("ERROR:ILLEGAL_MOVE");
}

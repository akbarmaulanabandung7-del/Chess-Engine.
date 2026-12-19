#include <jni.h>
#include <string>
#include "board.h"
#include "search.h"

using namespace ACE;

extern "C"
JNIEXPORT jstring JNICALL
Java_com_akbar_chessengine_MainActivity_nativeGetEngineName(
    JNIEnv* env,
    jobject
) {
    return env->NewStringUTF("Chess Engine");
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_akbar_chessengine_MainActivity_nativeFindBestMove(
    JNIEnv* env,
    jobject,
    jstring fenString,
    jint depth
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

    bool validMove = false;

    for (const auto& move : legalMoves) {
        if (move.from == result.bestMove.from &&
            move.to == result.bestMove.to &&
            move.promotion == result.bestMove.promotion) {
            validMove = true;
            break;
        }
    }

    if (!validMove) {
        return env->NewStringUTF("0000");
    }

    std::string move;
    move += char('a' + result.bestMove.from % 8);
    move += char('1' + result.bestMove.from / 8);
    move += char('a' + result.bestMove.to % 8);
    move += char('1' + result.bestMove.to / 8);

    if (result.bestMove.promotion != PIECE_TYPE_NB) {
        switch (result.bestMove.promotion) {
            case QUEEN:  move += 'q'; break;
            case ROOK:   move += 'r'; break;
            case BISHOP: move += 'b'; break;
            case KNIGHT: move += 'n'; break;
            default: break;
        }
    }

    return env->NewStringUTF(move.c_str());
}

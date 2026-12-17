
#include <iostream>
#include <string>
#include <sstream>
#include "board.h"

using namespace ACE;

class AkbarChessEngine {
private:
    Board board;

    bool applyUCIMove(const std::string& text) {
        if (text.length() != 4 && text.length() != 5)
            return false;

        if (text[0] < 'a' || text[0] > 'h' ||
            text[1] < '1' || text[1] > '8' ||
            text[2] < 'a' || text[2] > 'h' ||
            text[3] < '1' || text[3] > '8')
            return false;

        int from = (text[1] - '1') * 8 + (text[0] - 'a');
        int to = (text[3] - '1') * 8 + (text[2] - 'a');

        PieceType promotion = PIECE_TYPE_NB;

        if (text.length() == 5) {
            switch (text[4]) {
                case 'q': promotion = QUEEN; break;
                case 'r': promotion = ROOK; break;
                case 'b': promotion = BISHOP; break;
                case 'n': promotion = KNIGHT; break;
                default: return false;
            }
        }

        Color side = board.sideToMove;
        std::vector<Move> moves = generateLegalMoves(board, side);

        for (const Move& move : moves) {
            if (move.from == from &&
                move.to == to &&
                move.promotion == promotion) {
                return makeMove(board, move, side);
            }
        }

        return false;
    }

public:
    AkbarChessEngine() {
        newGame();
    }

    void uci() {
        std::cout << "id name Akbar Chess Engine\n";
        std::cout << "id author Akbar Maulana\n";
        std::cout << "uciok\n";
    }

    void isReady() {
        std::cout << "readyok\n";
    }

    void newGame() {
        initializeBoard(board);
    }

    void setPosition(const std::string& command) {
        std::istringstream stream(command);
        std::string token;

        stream >> token;

        if (!(stream >> token))
            return;

        if (token == "startpos") {
            initializeBoard(board);
        }
        else if (token == "fen") {
            std::string fen;
            std::string part;

            for (int i = 0; i < 6; ++i) {
                if (!(stream >> part)) {
                    std::cout << "info string Invalid FEN\n";
                    return;
                }

                if (!fen.empty())
                    fen += " ";

                fen += part;
            }

            Board newBoard = board;

            if (!loadFEN(newBoard, fen)) {
                std::cout << "info string Invalid FEN\n";
                return;
            }

            board = newBoard;
        }
        else {
            return;
        }

        if (!(stream >> token))
            return;

        if (token != "moves")
            return;

        while (stream >> token) {
            if (!applyUCIMove(token)) {
                std::cout << "info string Invalid move: "
                          << token << "\n";
                break;
            }
        }
    }

    void go() {
        std::cout << "info string Search not implemented\n";
        std::cout << "bestmove 0000\n";
    }

    void showBoard() {
        printBoard(board);
    }
};

int main() {
    AkbarChessEngine engine;
    std::string command;

    while (std::getline(std::cin, command)) {
        std::istringstream stream(command);
        std::string token;

        stream >> token;

        if (token == "uci") {
            engine.uci();
        }
        else if (token == "isready") {
            engine.isReady();
        }
        else if (token == "ucinewgame") {
            engine.newGame();
        }
        else if (token == "position") {
            engine.setPosition(command);
        }
        else if (token == "go") {
            engine.go();
        }
        else if (token == "d") {
            engine.showBoard();
        }
        else if (token == "quit") {
            break;
        }
    }

    return 0;
}

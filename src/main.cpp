
#include <iostream>
#include <string>
#include <sstream>
#include "board.h"

using namespace ACE;

class AkbarChessEngine {
private:
    Board board;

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
            return;
        }

        if (token == "fen") {
            std::string fen;
            std::string part;

            while (stream >> part) {
                if (part == "moves")
                    break;

                if (!fen.empty())
                    fen += " ";

                fen += part;
            }

            if (!loadFEN(board, fen)) {
                std::cout << "info string Invalid FEN\n";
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

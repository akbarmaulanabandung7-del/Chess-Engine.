
#include <iostream>
#include <string>

class AkbarChessEngine {
public:

    void uci() {
        std::cout << "id name Akbar Chess Engine\n";
        std::cout << "id author Akbar Maulana\n";
        std::cout << "uciok\n";
    }

    void isReady() {
        std::cout << "readyok\n";
    }

    void newGame() {
        std::cout << "info string New game initialized\n";
    }

    void go() {
        std::cout << "info string Search not implemented\n";
        std::cout << "bestmove 0000\n";
    }
};

int main() {
    AkbarChessEngine engine;
    std::string command;

    while (std::getline(std::cin, command)) {

        if (command == "uci") {
            engine.uci();
        }

        else if (command == "isready") {
            engine.isReady();
        }

        else if (command == "ucinewgame") {
            engine.newGame();
        }

        else if (command.rfind("position", 0) == 0) {
            // Board implementation coming soon.
        }

        else if (command.rfind("go", 0) == 0) {
            engine.go();
        }

        else if (command == "stop") {
            // Search control coming soon.
        }

        else if (command == "quit") {
            break;
        }
    }

    return 0;
}

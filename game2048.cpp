#include <iostream>
#include <conio.h>
#include "game/board.h"
#include "agents/agent.h"
#include "agents/RandomAgent.h"
#include "agents/minimax/ExpectimaxAgent.h"
#include "agents/GreedyAgent.h"

using namespace std;

void printBoard(Board& board) {
    auto state = board.GetState();

    cout << "\n---------------------------------\n";

    for (const auto& row : state) {
        cout << "|";

        for (int value : row) {
            if (value == 0) {
                cout << "     . |";
            }
            else {
                printf(" %5d |", value);
            }
        }

        cout << "\n---------------------------------\n";
    }
}

int main() {
    Board game;

    int mode = 0;

    while (true) {
        system("cls");
        cout << "Select a mode to play:\n";
        cout << "1. Normal Mode\n";
        cout << "2. Random AI\n";
        cout << "3. Expectimax AI\n";
        cout << "4. Greedy AI\n";

        int key = _getch();

        switch (key) {
            case '1' : mode = 1; break;
            case '2' : mode = 2; break;
            case '3' : mode = 3; break;
            case '4': mode = 4; break;
        }

        if (mode >= 1 && mode <= 4) {
            break;
		}

    }

    if (mode == 1) {
        while (!game.lossState()) {
            // Clear the terminal
            system("cls");

            cout << "2048 - C++ Edition\n";
            cout << "Use arrow keys to move\n";
            cout << "Press ESC to quit\n";

            printBoard(game);

            cout << "Score: " << game.getScore() << "\n";
            cout << "Moves: " << game.getMoves() << "\n";

            int key = _getch();
            string direction = "";

            if (key == 0 || key == 224) {
                key = _getch();

                switch (key) {
                case 72: direction = "up"; break;
                case 80: direction = "down"; break;
                case 75: direction = "left"; break;
                case 77: direction = "right"; break;
                }
            }
            else if (key == 27) {
                break;
            }

            if (!direction.empty()) {
                game.move(direction);
            }
        }

        if (game.lossState()) {
            system("cls");
            printBoard(game);
            cout << "Score: " << game.getScore() << "\n";
            cout << "Moves: " << game.getMoves() << "\n";
            cout << "\nGAME OVER!\n";
        }
        return 0;
    }

    Agent* agent = nullptr;

    if (mode == 2) {
        agent = new RandomAgent();
    }
    else if (mode == 3) {
        agent = new ExpectimaxAgent(2);
    }
    else if (mode == 4) {
        agent = new GreedyAgent();
	}

    while (!game.lossState()) {
        // Clear the terminal
        system("cls");

        cout << "2048 - C++ Edition\n";
		cout << "Mode: " << (mode == 2 ? "Random AI" : mode == 3 ? "Expectimax AI" : "Greedy AI") << "\n";

        printBoard(game);

        cout << "Score: " << game.getScore() << "\n";
        cout << "Moves: " << game.getMoves() << "\n";

		agent->makeMove(game);
    }

    if (game.lossState()) {
        system("cls");
        printBoard(game);
        cout << "Score: " << game.getScore() << "\n";
        cout << "Moves: " << game.getMoves() << "\n";
        cout << "\nGAME OVER!\n";
    }
    return 0;



    return 0;
}

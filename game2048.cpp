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

void testing() {
    int averageScore = 0;
    int maxScore = 0;
    vector<int> largestTile;
    int averageMoves = 0;

    for (int i = 0; i < 100; ++i) {
        Board game;
        RandomAgent agent;
        while (!game.lossState()) {
            agent.makeMove(game);
        }

        averageScore += game.getScore();
        maxScore = std::max(maxScore, game.getScore());
        largestTile.push_back(game.largestTile());
        averageMoves += game.getMoves();
    }
    averageScore /= 100;
    averageMoves /= 100;
    int averageLargestTile = std::accumulate(largestTile.begin(), largestTile.end(), 0) / largestTile.size();
    int maxTile = 0;
    for (int tile : largestTile) {
        if (tile > maxTile) {
            maxTile = tile;
        }
	}
    float successRate = 0;
    for (int tile : largestTile) {
        if (tile >= 2048) {
            successRate += 1;
        }
    }
    successRate /= 100.0f;

    cout << "\n--- Random Test Summary ---\n";
    cout << "Average Score: " << averageScore << "\n";
    cout << "Max Score: " << maxScore << "\n";
    cout << "Average Moves: " << averageMoves << "\n";
    cout << "Average Largest Tile: " << averageLargestTile << "\n";
    cout << "Largest Tile Achieved: " << maxTile << "\n";
    cout << "Success Rate (2048 or higher): " << successRate * 100 << "%\n";

    averageScore = 0;
    maxScore = 0;
    largestTile.clear();
    averageMoves = 0;

    for (int i = 0; i < 100; ++i) {
        Board game;
        GreedyAgent agent;
        while (!game.lossState()) {
            agent.makeMove(game);
        }

        averageScore += game.getScore();
        maxScore = std::max(maxScore, game.getScore());
        largestTile.push_back(game.largestTile());
        averageMoves += game.getMoves();
    }
    averageScore /= 100;
    averageMoves /= 100;
    averageLargestTile = std::accumulate(largestTile.begin(), largestTile.end(), 0) / largestTile.size();
    maxTile = 0;
    for (int tile : largestTile) {
        if (tile > maxTile) {
            maxTile = tile;
        }
    }
    successRate = 0;
    for (int tile : largestTile) {
        if (tile >= 2048) {
            successRate += 1;
        }
    }
    successRate /= 100.0f;

    cout << "\n--- Greedy Test Summary ---\n";
    cout << "Average Score: " << averageScore << "\n";
    cout << "Max Score: " << maxScore << "\n";
    cout << "Average Moves: " << averageMoves << "\n";
    cout << "Average Largest Tile: " << averageLargestTile << "\n";
    cout << "Largest Tile Achieved: " << maxTile << "\n";
    cout << "Success Rate (2048 or higher): " << successRate * 100 << "%\n";

    averageScore = 0;
    maxScore = 0;
    largestTile.clear();
    averageMoves = 0;

    for (int i = 0; i < 100; ++i) {
        Board game;
        ExpectimaxAgent agent(2);
        while (!game.lossState()) {
            agent.makeMove(game);
        }

        averageScore += game.getScore();
        maxScore = std::max(maxScore, game.getScore());
        largestTile.push_back(game.largestTile());
        averageMoves += game.getMoves();
    }
    averageScore /= 100;
    averageMoves /= 100;
    averageLargestTile = std::accumulate(largestTile.begin(), largestTile.end(), 0) / largestTile.size();
    maxTile = 0;
    for (int tile : largestTile) {
        if (tile > maxTile) {
            maxTile = tile;
        }
    }
    successRate = 0;
    for (int tile : largestTile) {
        if (tile >= 2048) {
            successRate += 1;
        }
	}
	successRate /= 100.0f;

    cout << "\n--- Expectimax Test Summary ---\n";
    cout << "Average Score: " << averageScore << "\n";
    cout << "Max Score: " << maxScore << "\n";
    cout << "Average Moves: " << averageMoves << "\n";
    cout << "Average Largest Tile: " << averageLargestTile << "\n";
    cout << "Largest Tile Achieved: " << maxTile << "\n";
    cout << "Success Rate (2048 or higher): " << successRate * 100 << "%\n";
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
            case '5': mode = 5; break;
        }

        if (mode >= 1 && mode <= 5) {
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
    else if (mode == 5) {
        testing();
		return 0;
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
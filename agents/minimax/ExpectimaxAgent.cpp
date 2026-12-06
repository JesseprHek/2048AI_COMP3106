#include "ExpectimaxAgent.h"

#include <algorithm>
#include <limits>

ExpectimaxAgent::ExpectimaxAgent(int searchDepth)
    : searchDepth(std::max(1, searchDepth)) {
}

// Executes the best move found on the actual game board
void ExpectimaxAgent::makeMove(Board& board) {
    std::vector<std::string> validMoves = getValidMoves(board);

    if (validMoves.empty()) {
        return;
    }

    double bestValue = -std::numeric_limits<double>::infinity();
    std::string bestMove;

    for (const auto& direction : validMoves) {
        // Simulate the player's move
        Board simulated = board;
        simulated.setState(board.simMove(direction));

        // Evaluate all possible tile spawn outcomes
        double value = chanceNode(simulated, searchDepth);

        if (value > bestValue) {
            bestValue = value;
            bestMove = direction;
        }
    }

    board.move(bestMove, true);
}

// MAX NODE
// the agent selects the move with the highest expected value
double ExpectimaxAgent::maxNode(const Board& board, int depth) {
    // Stop searching at the depth limit or when the game is over
    if (depth <= 0 || board.lossState()) {
        return evaluateBoard(board);
    }

    std::vector<std::string> validMoves = getValidMoves(board);

    if (validMoves.empty()) {
        return evaluateBoard(board);
    }

    double bestValue = -std::numeric_limits<double>::infinity();

    for (const auto& direction : validMoves) {
        // Simulate the selected direction
        Board simulated = board;
        simulated.setState(board.simMove(direction));

        // Account for the environment spawning a new tile
        double value = chanceNode(simulated, depth);
        bestValue = std::max(bestValue, value);
    }

    return bestValue;
}

// CHANCE NODE
// calculates the expected value of all possible tile spawns
double ExpectimaxAgent::chanceNode(const Board& board, int depth) {
    auto state = board.GetState();

    // Find all available empty cells
    std::vector<std::pair<int, int>> emptyCells;

    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (state[r][c] == 0) {
                emptyCells.emplace_back(r, c);
            }
        }
    }

    // If there are no empty cells, no tile can spawn
    if (emptyCells.empty()) {
        return maxNode(board, depth - 1);
    }

    double expectedValue = 0.0;
    const double emptyProbability = 1.0 / static_cast<double>(emptyCells.size());

    for (const auto& [r, c] : emptyCells) {
        // Simulate spawning a 2 (90% probability)
        {
            Board simulated = board;

            auto newState = state;
            newState[r][c] = 2;

            simulated.setState(newState);
            expectedValue += emptyProbability * 0.9 * maxNode(simulated, depth - 1);
        }

        // Simulate spawning a 4 (10% probability)
        {
            Board simulated = board;

            auto newState = state;
            newState[r][c] = 4;

            simulated.setState(newState);
            expectedValue += emptyProbability * 0.1 * maxNode(simulated, depth - 1);
        }
    }

    return expectedValue;
}

// Evaluates a board using the heuristic
double ExpectimaxAgent::evaluateBoard(const Board& board) const {
    return heuristic.evaluate(board);
}

// Returns all directions that actually change the board
std::vector<std::string> ExpectimaxAgent::getValidMoves(const Board& board) const {
    const std::vector<std::string> directions = { "up", "down", "left", "right" };
    std::vector<std::string> validMoves;

    const auto currentState = board.GetState();

    for (const auto& direction : directions) {
        if (board.simMove(direction) != currentState) {
            validMoves.push_back(direction);
        }
    }

    return validMoves;
}

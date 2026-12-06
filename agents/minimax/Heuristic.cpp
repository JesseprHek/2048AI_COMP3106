#include "Heuristic.h"

#include <algorithm>
#include <cmath>

// Overall quality of a board state using both weights
double Heuristic::evaluate(const Board& board) const {
    return
        emptyWeight * emptyCells(board) +
        cornerWeight * cornerPosition(board);
}

// Empty cell component
// counts how many tiles have a value of 0 on the full board
double Heuristic::emptyCells(const Board& board) const {
    const auto state = board.GetState();

    int empty = 0;

    for (const auto& row : state) {
        for (int tile : row) {
            if (tile == 0) {
                ++empty;
            }
        }
    }

    return static_cast<double>(empty);
}

// Corner positioning component
// identifies the biggest tile on the board and checks if its in any corner
double Heuristic::cornerPosition(const Board& board) const {
    const auto state = board.GetState();

    int largestTile = 0;

    for (const auto& row : state) {
        for (int tile : row) {
            largestTile = std::max(largestTile, tile);
        }
    }

    // Check each corner
    const bool inCorner =
        state[0][0] == largestTile ||
        state[0][3] == largestTile ||
        state[3][0] == largestTile ||
        state[3][3] == largestTile;

    return inCorner ? std::log2(largestTile) : 0.0;
}

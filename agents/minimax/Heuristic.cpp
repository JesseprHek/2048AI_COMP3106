#include "Heuristic.h"

#include <algorithm>
#include <cmath>

// Overall quality of a board state using both weights
double Heuristic::evaluate(const Board& board) const {
    return
        emptyWeight * emptyCells(board) +
        cornerWeight * cornerPosition(board) +
        smoothnessWeight * smoothness(board) +
        mergeWeight * mergePotential(board);
}

// Empty cell component
// counts how many tiles have a value of 0 on the full board
// having more tiles with a value of 0 results in a better score for the board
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
// the biggest tile being in a corner results in a better score for the board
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

// Smoothness component
// checks for horizontal/vertical non-zero tile pairs
// the bigger difference between the two tiles results in a worse score for the board
double Heuristic::smoothness(const Board& board) const {
    const auto state = board.GetState();

    double horizontal = 0.0;
    double vertical = 0.0;

    // Evaluate horizontal ordering
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 3; ++c) {
            int current = state[r][c];
            int next = state[r][c + 1];

            if (current == 0 || next == 0)
                continue;

            double difference = std::abs(std::log2(current) - std::log2(next));
            horizontal -= difference;
        }
    }

    // Evaluate vertical ordering
    for (int c = 0; c < 4; ++c) {
        for (int r = 0; r < 3; ++r) {
            int current = state[r][c];
            int next = state[r + 1][c];

            if (current == 0 || next == 0)
                continue;

            double difference = std::abs(std::log2(current) - std::log2(next));
            vertical -= difference;
        }
    }

    return horizontal + vertical;
}

// Merge potential component
// checks for horizontal/vertical non-zero tile pairs
// equal value tile pairs (which can merge) results in a better score for the board
double Heuristic::mergePotential(const Board& board) const {
    const auto state = board.GetState();

    double score = 0.0;

    // Check horizontal neighbors
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 3; ++c) {
            int current = state[r][c];
            int next = state[r][c + 1];

            if (current != 0 && current == next) {
                score += std::log2(current);
            }
        }
    }

    // Check vertical neighbors
    for (int c = 0; c < 4; ++c) {
        for (int r = 0; r < 3; ++r) {
            int current = state[r][c];
            int next = state[r + 1][c];

            if (current != 0 && current == next) {
                score += std::log2(current);
            }
        }
    }

    return score;
}

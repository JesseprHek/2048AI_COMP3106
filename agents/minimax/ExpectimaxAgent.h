#pragma once

#include "../agent.h"
#include "../../game/board.h"
#include "Heuristic.h"

#include <string>
#include <vector>

class ExpectimaxAgent : public Agent {
    public:
        explicit ExpectimaxAgent(int searchDepth = 3);

        void makeMove(Board& board) override;

        void setSearchDepth(int depth) {
            searchDepth = std::max(1, depth);
		}

    private:
        Heuristic heuristic;
        int searchDepth;

        // MAX node: chooses the best available move
        double maxNode(const Board& board, int depth);

        // CHANCE node: calculates the expected value of tile spawns
        double chanceNode(const Board& board, int depth);

        double evaluateBoard(const Board& board) const;
        std::vector<std::string> getValidMoves(const Board& board) const;
};

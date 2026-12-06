#pragma once

#include "../../game/board.h"

class Heuristic {
    public:
        Heuristic() = default;

        double evaluate(const Board& board) const;

    private:
        // Heuristic components
        double emptyCells(const Board& board) const;
        double cornerPosition(const Board& board) const;

        // Heuristic weights
        double emptyWeight = 1.0;
        double cornerWeight = 1.0;
};

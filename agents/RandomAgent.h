#pragma once

#include "agent.h"
#include <cstdlib>

class RandomAgent : public Agent {
	public:
		RandomAgent() = default;
		void makeMove(Board& board) override {
			const std::vector<std::string> directions = {"up", "down", "left", "right"};
			std::string move = directions[std::rand() % directions.size()];
			board.move(move, true);
		}
};
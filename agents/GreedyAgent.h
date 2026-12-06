#pragma once

#include "minimax/ExpectimaxAgent.h"
#include <cstdlib>

class GreedyAgent : public ExpectimaxAgent {
public:
	GreedyAgent() {
		setSearchDepth(1); // Set search depth to 1 for greedy behavior
	}
};
#pragma once

#include "../game/board.h"

class Agent {
	public:
		Agent() = default;
		virtual void makeMove(Board& board) = 0;
};
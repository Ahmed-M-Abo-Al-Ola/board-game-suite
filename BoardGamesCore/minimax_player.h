#pragma once
#include "BoardGame_Framework.h"
#include "common.h"
#include <limits>


class MinimaxPlayer : public bgf::Player<char> {
private:
	char opponent_symbol;
	int max_depth;
	PlacementBoard& sim_board;
	double _minimax(int cur_depth = 1, bool is_maximizing = true, 
		double alpha = -std::numeric_limits<double>::infinity(), double beta = std::numeric_limits<double>::infinity());

public:
	MinimaxPlayer(PlacementBoard& sim_board, int max_depth, std::string name, char symbol, char opp_symbol);
	std::optional<bgf::Move<char>> choose_move() override;
	virtual double evaluate() const = 0;
};

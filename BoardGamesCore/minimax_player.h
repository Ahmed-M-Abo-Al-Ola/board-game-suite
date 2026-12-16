#pragma once
#include "BoardGame_Framework.h"
#include "common.h"
#include <limits>


class MinimaxPlayer : public bgf::Player<char> {
private:
	int max_depth;
	double _minimax(bgf::Board<char>& sim_board, int cur_depth = 1, bool is_maximizing = true,
		double alpha = -std::numeric_limits<double>::infinity(), double beta = std::numeric_limits<double>::infinity());

protected:
	bgf::Player<char> opponent;

public:
	MinimaxPlayer(std::string name, char symbol, int max_depth, char opp_symbol);
	std::optional<bgf::Move<char>> choose_move() override;
	virtual double evaluate(bgf::Board<char>& sim_board) const = 0;
};

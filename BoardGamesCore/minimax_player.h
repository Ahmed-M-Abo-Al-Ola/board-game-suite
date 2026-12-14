#pragma once
#include "BoardGame_Framework.h"

class MinimaxPlayer : public bgf::Player<char> {
private:
	char opponent_symbol;
	int depth;
	bgf::Board<char>& sim_board;
	int _minimax(bool is_maximizing);

public:
	MinimaxPlayer(bgf::Board<char>& sim_board, int depth, std::string name, char symbol, char opp_symbol);
	std::optional<bgf::Move<char>> choose_move() override;
};

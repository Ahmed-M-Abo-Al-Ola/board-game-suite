#pragma once
#include "common.h"
#include "minimax_player.h"

class PyramidBoard : public PlacementBoard {

public:
	PyramidBoard();
	bool is_win(const bgf::Player<char> &player) const override;
	bool is_draw(const bgf::Player<char> &player) const override;
	bool undo_move(const bgf::Move<char> &move) override;
	std::unique_ptr<bgf::Board<char>> clone() const override;
};

class PyramidAI : public MinimaxPlayer {
private:
	char opponent;

public:
	PyramidAI(std::string name, char symbol, char opponent, int depth)
		: MinimaxPlayer(name, symbol, depth, opponent), opponent(opponent) {}

	double evaluate(bgf::Board<char>& sim_board) const override;
};
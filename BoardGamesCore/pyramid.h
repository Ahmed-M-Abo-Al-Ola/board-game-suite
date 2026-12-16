#pragma once
#include "minimax_player.h"

class PyramidBoard : public PlacementBoard {
public:
	PyramidBoard();
	bool is_win(const bgf::Player<char>& player) const override;
	bool is_draw(const bgf::Player<char>& player) const override;
	std::unique_ptr<bgf::Board<char>> clone() const override;
};

class PyramidAI : public MinimaxPlayer {
private:
	static const int AI_DEPTH = 10;

public:
	PyramidAI(std::string name, char symbol, char opp_symbol) : MinimaxPlayer(name, symbol, AI_DEPTH, opp_symbol) {}
	double evaluate(bgf::Board<char>& sim_board) const override;
};

class PyramidUI : public GridUI {
protected:
	std::shared_ptr<bgf::Player<char>> make_ai(const std::string& name, char symbol, char opponent) const override;

public:
	PyramidUI() : GridUI('X', 'O') {}
};

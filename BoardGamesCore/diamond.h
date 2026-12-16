#pragma once
#include "minimax_player.h"

class DiamondBoard : public PlacementBoard {
public:
	static const char WALL = '#';
	DiamondBoard();
	bool is_win(const bgf::Player<char>& player) const override;
	bool is_draw(const bgf::Player<char>& player) const override;
	bool undo_move(const bgf::Move<char>& move) override;
	std::unique_ptr<bgf::Board<char>> clone() const override;
};


class DiamondUI : public GridUI {
public:
	DiamondUI(char sym1, char sym2) : GridUI(sym1, sym2) {}
	std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
};


class DiamondMinimaxPlayer : public MinimaxPlayer {
private:
	static const int AI_DEPTH = 6;
	bgf::Player<char> opponent;
	static double line_score(const Grid& g, char sym);

public:
	DiamondMinimaxPlayer(std::string name, char symbol, char opp_symbol)
		: MinimaxPlayer(name, symbol, AI_DEPTH, opp_symbol), opponent("opponent", opp_symbol, bgf::PlayerType::HUMAN) {}
	double evaluate(bgf::Board<char>& sim_board) const override;
};

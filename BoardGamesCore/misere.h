#pragma once
#include "minimax_player.h"

class MisereBoard : public PlacementBoard {
public:
	MisereBoard();
	bool is_win(const bgf::Player<char>& player) const override;
	bool is_lose(const bgf::Player<char>& player) const override;
	bool is_draw(const bgf::Player<char>& player) const override;
	bool undo_move(const bgf::Move<char>& move) override;
	std::unique_ptr<bgf::Board<char>> clone() const override;
};


class MisereUI : public GridUI {
public:
	MisereUI(char sym1, char sym2) : GridUI(sym1, sym2) {}
	std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
};


class MisereMinimaxPlayer : public MinimaxPlayer {
private:
	static const int AI_DEPTH = 10;
	bgf::Player<char> opponent;

public:
	MisereMinimaxPlayer(std::string name, char symbol, char opp_symbol)
		: MinimaxPlayer(name, symbol, AI_DEPTH, opp_symbol), opponent("opponent", opp_symbol, bgf::PlayerType::HUMAN) {}
	double evaluate(bgf::Board<char>& sim_board) const override;
};

#pragma once
#include "common.h"
#include "minimax_player.h"


class FourInARowBoard : public PlacementBoard {
private:
	bool _is_full_col(int y) const;
	int _get_x_from_y(int y) const;

public:
	FourInARowBoard() : PlacementBoard(6, 7) {}
	bool update_board(const bgf::Move<char>& move) override;
	bool is_win(const bgf::Player<char>& player) const override;
	bool is_lose(const bgf::Player<char>& player) const override;
	bool is_draw(const bgf::Player<char>& player) const override;
	bool game_is_over(const bgf::Player<char>& player) const override;
	bool undo_move(const bgf::Move<char>& move) override;
	std::unique_ptr<bgf::Board<char>> clone() const override;
};


class FourInARowUI : public GridUI {
public:
	FourInARowUI(char sym1, char sym2) : GridUI(sym1, sym2) {}
	std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
	//std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
};


class FourInARowMinimaxPlayer : public MinimaxPlayer {
public:
	FourInARowMinimaxPlayer(std::string name, char symbol, int max_depth, char opp_symbol) : MinimaxPlayer(name, symbol, max_depth, opp_symbol) {}
	double evaluate(bgf::Board<char>& sim_board) const override;
};

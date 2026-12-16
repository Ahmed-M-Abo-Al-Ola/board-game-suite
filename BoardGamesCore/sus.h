#pragma once
#include "common.h"
#include "BoardGame_Framework.h"
#include "minimax_player.h"
#include <cstdint>

class SUSBoard : public PlacementBoard {
private:
	std::array<int, 2> scores = {}; // {s, u}
	int _alternate(int x, int y, int d, int c) const;
	bool _has_sus(int x, int y, int d) const;
	int _count_sus(int x, int y) const;

public:
	SUSBoard();
	bool update_board(const bgf::Move<char>& move) override;
	bool game_is_over(const bgf::Player<char>& player) const override;
	bool is_win(const bgf::Player<char>& player) const override;
	bool is_lose(const bgf::Player<char>& player) const override;
	bool is_draw(const bgf::Player<char>& player) const override;
	bool undo_move(const bgf::Move<char>& move) override;
	std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
	std::unique_ptr<bgf::Board<char>> clone() const override;
	std::array<int, 2> get_scores() const;
};


class SUSUI : public GridUI {
public:
	SUSUI(char sym1, char sym2) : GridUI(sym1, sym2) {}
	std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
};


class SUSMinimaxPlayer : public MinimaxPlayer {
public:
	SUSMinimaxPlayer(std::string name, char symbol, int max_depth, char opp_symbol) : MinimaxPlayer(name, symbol, max_depth, opp_symbol) {}
	double evaluate(bgf::Board<char>& sim_board) const override;
};

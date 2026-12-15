#pragma once
#include "common.h"
#include "BoardGame_Framework.h"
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
	double evaluate(char symbol) const override;
};
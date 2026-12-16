#pragma once
#include "common.h"

class FourByFourBoard : public PlacementBoard {
public:
	FourByFourBoard();
	bool update_board(const bgf::Move<char>& move) override;
	std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
	bool is_win(const bgf::Player<char>& player) const override;
	bool is_draw(const bgf::Player<char>& player) const override;
};

class FourByFourUI : public GridUI {
public:
	FourByFourUI() : GridUI('X', 'O') {}
	std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

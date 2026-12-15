#pragma once
#include "common.h"

class ObstaclesBoard : public PlacementBoard {
private:
	int n_moves;
	int n_blank;

public:
	ObstaclesBoard();
	bool update_board(const bgf::Move<char> &move) override;
	std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
	bool is_win(const bgf::Player<char> &player) const override;
	bool is_draw(const bgf::Player<char> &player) const override;
};

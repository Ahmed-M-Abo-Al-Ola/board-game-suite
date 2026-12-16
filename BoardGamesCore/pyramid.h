#pragma once
#include "common.h"

class PyramidBoard : public PlacementBoard {

public:
	PyramidBoard();
	bool update_board(const bgf::Move<char> &move) override;
	bool is_win(const bgf::Player<char> &player) const override;
	bool is_draw(const bgf::Player<char> &player) const override;
};

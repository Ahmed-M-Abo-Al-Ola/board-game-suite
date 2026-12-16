#pragma once
#include "common.h"


class FourInARowBoard : public PlacementBoard {
public:
	FourInARowBoard() : PlacementBoard(6, 7) {}
	bool is_win(const bgf::Player<char>& player) const override;
	bool is_lose(const bgf::Player<char>& player) const override;
	bool is_draw(const bgf::Player<char>& player) const override;
	bool game_is_over(const bgf::Player<char>& player) const override;
	bool undo_move(const bgf::Move<char>& move) override;
	std::unique_ptr<bgf::Board<char>> clone() const override;
};

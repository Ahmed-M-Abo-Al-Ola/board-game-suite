#pragma once
#include "common.h"


class FourInARowBoard : public PlacementBoard {
private:
	bool _is_full_col(int x) const;
	int _get_y_from_x(int x) const;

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

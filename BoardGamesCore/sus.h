#pragma once
#include "common.h"
#include "BoardGame_Framework.h"
#include <cstdint>

class SUSBoard : PlacementBoard {
private:
	uint8_t s_score = 0, u_score = 0;

public:
	SUSBoard();
	bool update_board(const bgf::Move<char>& move) override;
	bool game_is_over(const bgf::Player<char>& player) const override;
	bool is_win(const bgf::Player<char>& player) const override;
	bool is_lose(const bgf::Player<char>& player) const override;
	bool is_draw(const bgf::Player<char>& player) const override;
};
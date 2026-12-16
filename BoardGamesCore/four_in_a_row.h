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
	std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
};


class FourInARowMinimaxPlayer : public MinimaxPlayer {
private:
	static constexpr std::array<int, 81> WINDOW_SCORES = []() constexpr {
		std::array<int, 81> table = {};
		for (int code = 0; code < 81; code++) {
			int tmp = code, ai = 0, opp = 0;
			for (int i = 0; i < 4; i++) {
				int cell = tmp % 3; // extracts the first cell value
				if (cell == 1) ai++;
				if (cell == 2) opp++;
				tmp /= 3; // shifts the trits (base-3 bits) of tmp
			}
			if (ai > 0 && opp > 0) table[code] = 0;
			else if (ai == 4) table[code] = 100000;
			else if (opp == 4) table[code] = -100000;
			else if (ai == 3) table[code] = 50;
			else if (opp == 3) table[code] = -80;
			else if (ai == 2) table[code] = 10;
			else if (opp == 2) table[code] = -12;
		}
		return table;
	}();
	static constexpr int HEAT_MAP[6][7] = {
		{ 3, 4,  5,  7,  5, 4, 3 },
		{ 4, 6,  8, 10,  8, 6, 4 },
		{ 5, 8, 11, 13, 11, 8, 5 },
		{ 5, 8, 11, 13, 11, 8, 5 },
		{ 4, 6,  8, 10,  8, 6, 4 },
		{ 3, 4,  5,  7,  5, 4, 3 }
	};

public:
	FourInARowMinimaxPlayer(std::string name, char symbol, int max_depth, char opp_symbol) : MinimaxPlayer(name, symbol, max_depth, opp_symbol) {}
	double evaluate(bgf::Board<char>& sim_board) const override;
};

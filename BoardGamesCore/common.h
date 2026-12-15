#pragma once

#include "BoardGame_Framework.h"
#include <vector>
#include <memory>
#include <array>
#include <optional>

using Grid = std::vector<std::vector<char>>;

const char BLANK = ' ';
const int DIRS[4][2] = { { 0, 1 },{ 1, 0 },{ 1, 1 },{ 1, -1 } };

int count_runs(const Grid& g, char sym, int len, int d);
int count_runs(const Grid& g, char sym, int len);
bool has_run(const Grid& g, char sym, int len);


class PlacementBoard : public bgf::Board<char> {
public:
	PlacementBoard(int rows, int cols) : bgf::Board<char>(rows, cols, BLANK) {}
	bool update_board(const bgf::Move<char>& move) override;
	std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
	bool is_full() const;
	virtual double evaluate(char symbol) const = 0;
};


class GridUI : public bgf::ConsoleUI<char> {
protected:
	char sym1, sym2;
	void discard_input();

public:
	GridUI(char sym1, char sym2) : bgf::ConsoleUI<char>(3), sym1(sym1), sym2(sym2) {}
	std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
	std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
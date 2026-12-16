#pragma once
#include "minimax_player.h"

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
	std::unique_ptr<bgf::Board<char>> clone() const override;
	int get_score(char symbol) const;
};


class SUSUI : public GridUI {
protected:
	std::shared_ptr<bgf::Player<char>> make_ai(const std::string& name, char symbol, char opponent) const override;

public:
	SUSUI() : GridUI('S', 'U') {}
};


class SUSMinimaxPlayer : public MinimaxPlayer {
private:
	static const int AI_DEPTH = 9;

public:
	SUSMinimaxPlayer(std::string name, char symbol, char opp_symbol) : MinimaxPlayer(name, symbol, AI_DEPTH, opp_symbol) {}
	double evaluate(bgf::Board<char>& sim_board) const override;
};

#pragma once
#include "common.h"
#include "minimax_player.h"

class ObstaclesBoard : public PlacementBoard {
private:
	int n_moves;
	int n_blank;
	bool spawning = true;

public:
	ObstaclesBoard();
	bool update_board(const bgf::Move<char>& move) override;
	bool undo_move(const bgf::Move<char>& move) override;
	std::unique_ptr<bgf::Board<char>> clone() const override;
	std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
	bool is_win(const bgf::Player<char>& player) const override;
	bool is_draw(const bgf::Player<char>& player) const override;
};

class ObstaclesAI : public MinimaxPlayer {
private:
	char opponent;

public:
	ObstaclesAI(std::string name, char symbol, char opponent, int depth)
		: MinimaxPlayer(name, symbol, depth, opponent), opponent(opponent) {}

	double evaluate(bgf::Board<char>& sim_board) const override;
};

class ObstaclesUI : public GridUI {
public:
	ObstaclesUI() : GridUI('X', 'O') {}

	std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
};

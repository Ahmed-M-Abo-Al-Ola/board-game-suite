#pragma once
#include "common.h"
#include "minimax_player.h"
#include <random>

class ObstaclesBoard : public PlacementBoard {
private:
	int n_blank;
	std::mt19937 gen{ std::random_device{}() };
	bool spawning = true;

public:
	ObstaclesBoard();
	bool update_board(const bgf::Move<char>& move) override;
	bool undo_move(const bgf::Move<char>& move) override;
	std::unique_ptr<bgf::Board<char>> clone() const override;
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
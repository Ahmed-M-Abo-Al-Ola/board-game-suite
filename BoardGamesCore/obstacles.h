#pragma once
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
	static const int AI_DEPTH = 3;

public:
	ObstaclesAI(std::string name, char symbol, char opp_symbol) : MinimaxPlayer(name, symbol, AI_DEPTH, opp_symbol) {}
	double evaluate(bgf::Board<char>& sim_board) const override;
};

class ObstaclesUI : public GridUI {
protected:
	std::shared_ptr<bgf::Player<char>> make_ai(const std::string& name, char symbol, char opponent) const override;

public:
	ObstaclesUI() : GridUI('X', 'O') {}
};

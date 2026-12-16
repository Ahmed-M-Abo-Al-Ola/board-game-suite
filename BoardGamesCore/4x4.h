#pragma once
#include "common.h"
#include "minimax_player.h"

class FourByFourBoard : public PlacementBoard {
public:
	FourByFourBoard();
	bool update_board(const bgf::Move<char>& move) override;
	std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
	bool is_win(const bgf::Player<char>& player) const override;
	bool is_draw(const bgf::Player<char>& player) const override;
	bool undo_move(const bgf::Move<char>& move) override;
	std::unique_ptr<bgf::Board<char>> clone() const override;
};

class FourByFourAI : public MinimaxPlayer {
private:
	char opponent;

public:
	FourByFourAI(std::string name, char symbol, char opponent, int depth)
		: MinimaxPlayer(name, symbol, depth, opponent), opponent(opponent) {}

	double evaluate(bgf::Board<char>& sim_board) const override;
};

class FourByFourUI : public GridUI {
public:
	FourByFourUI() : GridUI('X', 'O') {}
	std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
	std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

#include "minimax_player.h"
#include <limits>
#include <algorithm>


MinimaxPlayer::MinimaxPlayer(PlacementBoard& sim_board, int max_depth, std::string name, char symbol, char opp_symbol) : 
	bgf::Player<char>(name, symbol, bgf::PlayerType::AI), sim_board(sim_board), max_depth(max_depth), opponent_symbol(opp_symbol) {}


double MinimaxPlayer::_minimax(int cur_depth, bool is_maximizing, double alpha, double beta) {
	bgf::Player<char> opp_probe("oop", opponent_symbol, bgf::PlayerType::HUMAN);
	if (cur_depth >= max_depth || sim_board.game_is_over(*this) || sim_board.game_is_over(opp_probe))
		return evaluate();

	if (is_maximizing) {
		double best_score = -std::numeric_limits<double>::infinity();
		for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
			sim_board.update_board(move);
			best_score = std::max(best_score, _minimax(cur_depth + 1, false, alpha, beta));
			sim_board.undo_move(move);
			alpha = std::max(alpha, best_score);
			if (beta <= alpha) break;
		}
		return best_score;
	} else {
		double best_score = std::numeric_limits<double>::infinity();
		for (const auto& move : sim_board.get_valid_moves(opponent_symbol)) {
			sim_board.update_board(move);
			best_score = std::min(best_score, _minimax(cur_depth + 1, true, alpha, beta));
			sim_board.undo_move(move);
			beta = std::min(beta, best_score);
			if (beta <= alpha) break;
		}
		return best_score;
	}
}


std::optional<bgf::Move<char>> MinimaxPlayer::choose_move() {
	double best_score = -std::numeric_limits<double>::infinity();
	std::optional<bgf::Move<char>> best_move = std::nullopt;
	auto legal_moves = sim_board.get_valid_moves(this->symbol);
	for (const auto& move : legal_moves) {
		sim_board.update_board(move);
		double cur_score = _minimax(2, false, best_score);
		sim_board.undo_move(move);
		if (cur_score > best_score) {
			best_score = cur_score;
			best_move = move;
		}
	}
	return best_move;
}

#include "minimax_player.h"
#include <limits>
#include <algorithm>


MinimaxPlayer::MinimaxPlayer(PlacementBoard& sim_board, int max_depth, std::string name, char symbol, char opp_symbol) : 
	bgf::Player<char>(name, symbol, bgf::PlayerType::AI), sim_board(sim_board), max_depth(max_depth), opponent_symbol(opp_symbol) {}


double MinimaxPlayer::_minimax(int cur_depth, bool is_maximizing, double alpha, double beta) {
	if (cur_depth == max_depth || sim_board.game_is_over(*this))
		return sim_board.evaluate();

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

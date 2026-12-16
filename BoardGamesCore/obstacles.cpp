#include "obstacles.h"

ObstaclesBoard::ObstaclesBoard() : PlacementBoard(6, 6), n_blank(6 * 6) {}

bool ObstaclesBoard::update_board(const bgf::Move<char>& move) {
	if (!PlacementBoard::update_board(move)) return false;
	n_blank--;

	int obstacles = 0;
	if (spawning && n_moves % 2 == 0) {
		std::uniform_int_distribution<int> dist(0, 5);

		while (obstacles != 2 && n_blank > 0) {
			int random_x = dist(gen);
			int random_y = dist(gen);

			if (board[random_x][random_y] == BLANK) {
				board[random_x][random_y] = WALL;
				obstacles++;
				n_blank--;
			}
		}
	}

	return true;
}

bool ObstaclesBoard::undo_move(const bgf::Move<char>& move) {
	if (!PlacementBoard::undo_move(move)) return false;
	n_blank++;
	return true;
}

std::unique_ptr<bgf::Board<char>> ObstaclesBoard::clone() const {
	// Simulation copies never spawn random obstacles, so minimax stays deterministic.
	auto copy = std::make_unique<ObstaclesBoard>(*this);
	copy->spawning = false;
	return copy;
}

bool ObstaclesBoard::is_win(const bgf::Player<char>& player) const {
	return has_run(board, player.get_symbol(), 4);
}

bool ObstaclesBoard::is_draw(const bgf::Player<char>& player) const {
	return is_full() && !is_win(player);
}

double ObstaclesAI::evaluate(bgf::Board<char>& sim_board) const {
	const Grid& g = sim_board.get_board_matrix();
	if (has_run(g, symbol, 4)) return 1000;
	if (has_run(g, opponent.get_symbol(), 4)) return -1000;
	return count_runs(g, symbol, 3) - count_runs(g, opponent.get_symbol(), 3)
		+ count_runs(g, symbol, 2) - count_runs(g, opponent.get_symbol(), 2);
}

std::shared_ptr<bgf::Player<char>> ObstaclesUI::make_ai(const std::string& name, char symbol, char opponent) const {
	return std::make_shared<ObstaclesAI>(name, symbol, opponent);
}

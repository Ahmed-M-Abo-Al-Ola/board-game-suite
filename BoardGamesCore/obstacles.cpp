#include "obstacles.h"
#include "common.h"
#include <random>

namespace {
const int AI_DEPTH = 2;
}

ObstaclesBoard::ObstaclesBoard() : PlacementBoard(6, 6), n_moves(0), n_blank(6 * 6) {}

bool ObstaclesBoard::update_board(const bgf::Move<char>& move) {
	if (!PlacementBoard::update_board(move)) return false;
	n_moves++;
	n_blank--;

	int obstacles = 0;
	if (spawning && n_moves % 2 == 0) {
		// generate a random seed for obstacle (x,y)
		std::random_device rd;
		std::mt19937 gen(rd());
		std::uniform_int_distribution<int> dist(0, 5);

		while (obstacles != 2 && n_blank >= 2) {
			int random_x = dist(gen);
			int random_y = dist(gen);

			if (board[random_x][random_y] == BLANK) {
				board[random_x][random_y] = '#';
				obstacles++;
				n_blank--;
			}
		}
	}

	return true;
}

bool ObstaclesBoard::undo_move(const bgf::Move<char>& move) {
	int x = move.get_x();
	int y = move.get_y();
	if (!in_bounds(x, y) || board[x][y] == BLANK) return false;
	board[x][y] = BLANK;
	n_moves--;
	n_blank++;
	bgf::Board<char>::n_moves--;
	return true;
}

std::unique_ptr<bgf::Board<char>> ObstaclesBoard::clone() const {
	// Simulation copies never spawn random obstacles, so minimax stays deterministic.
	auto copy = std::make_unique<ObstaclesBoard>(*this);
	copy->spawning = false;
	return copy;
}

std::vector<bgf::Move<char>> ObstaclesBoard::get_valid_moves(char symbol) const {
	return PlacementBoard::get_valid_moves(symbol);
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
	if (has_run(g, opponent, 4)) return -1000;
	return count_runs(g, symbol, 3) - count_runs(g, opponent, 3)
		+ count_runs(g, symbol, 2) - count_runs(g, opponent, 2);
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> ObstaclesUI::setup_players() {
	std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
	char symbols[2] = { sym1, sym2 };

	for (int i = 0; i < 2; i++) {
		char mine = symbols[i];
		char theirs = symbols[1 - i];
		std::string label = std::string("Player ") + mine;
		std::string name = prompt_player_name(label);
		bgf::PlayerType type = prompt_player_type(label);

		if (type == bgf::PlayerType::AI)
			players[i] = std::make_shared<ObstaclesAI>(name, mine, theirs, AI_DEPTH);
		else if (type == bgf::PlayerType::RANDOM)
			players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, mine);
		else
			players[i] = std::make_shared<bgf::Player<char>>(name, mine, bgf::PlayerType::HUMAN);
	}
	return players;
}

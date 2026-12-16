#include "common.h"
#include <string>
#include <vector>
#include <array>
#include <optional>
#include <limits>


int count_runs(const Grid& g, char sym, int len, int d) {
	int total = 0, ROWS = (int)g.size(), COLS = (int)g[0].size();
	for (int r = 0; r < ROWS; r++) {
		for (int c = 0; c < COLS; c++) {
			bool all_match = true;
			for (int k = 0; k < len; k++) {
				int r_cur = r + DIRS[d][0] * k;
				int c_cur = c + DIRS[d][1] * k;
				if (r_cur < 0 || r_cur >= ROWS || c_cur < 0 || c_cur >= COLS || g[r_cur][c_cur] != sym) {
					all_match = false;
					break;
				}
			}
			if (all_match) total++;
		}
	}
	return total;
}


int count_runs(const Grid& g, char sym, int len) {
	int total = 0;
	for (int d = 0; d < 4; d++) total += count_runs(g, sym, len, d);
	return total;
}


bool has_run(const Grid& g, char sym, int len) {
	return count_runs(g, sym, len) > 0;
}


bool PlacementBoard::update_board(const bgf::Move<char>& move) {
	int x = move.get_x();
	int y = move.get_y();
	if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
	board[x][y] = move.get_symbol();
	n_moves++;
	return true;
}


bool PlacementBoard::undo_move(const bgf::Move<char>& move) {
	int x = move.get_x(), y = move.get_y();
	if (!in_bounds(x, y) || move.get_symbol() == BLANK || move.get_symbol() == WALL || board[x][y] != move.get_symbol()) return false;
	board[x][y] = BLANK;
	n_moves--;
	return true;
}


std::vector<bgf::Move<char>> PlacementBoard::get_valid_moves(char symbol) const {
	std::vector<bgf::Move<char>> moves = {};
	for (int r = 0; r < rows; r++)
		for (int c = 0; c < columns; c++)
			if (board[r][c] == BLANK) moves.emplace_back(r, c, symbol);
	return moves;
}


bool PlacementBoard::is_full() const {
	for (int r = 0; r < rows; r++)
		for (int c = 0; c < columns; c++)
			if (board[r][c] == BLANK) return false;
	return true;
}


void GridUI::discard_input() {
	if (std::cin.eof()) std::exit(0);
	std::cin.clear();
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}


std::shared_ptr<bgf::Player<char>> GridUI::make_ai(const std::string&, char, char) const {
	return nullptr;
}


std::array<std::shared_ptr<bgf::Player<char>>, 2> GridUI::setup_players() {
	std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
	char symbols[2] = { sym1, sym2 };

	for (int i = 0; i < 2; i++) {
		char sym = symbols[i];
		std::string label = std::string("Player ") + sym;
		std::string name = prompt_player_name(label);
		bgf::PlayerType type = prompt_player_type(label);

		if (type == bgf::PlayerType::AI) {
			players[i] = make_ai(name, sym, symbols[1 - i]);
			if (players[i]) continue;
			display_message("This game has no smart AI. Using a random player.");
			type = bgf::PlayerType::RANDOM;
		}

		if (type == bgf::PlayerType::RANDOM)
			players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, sym);
		else
			players[i] = std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
	}
	return players;
}


std::optional<bgf::Move<char>> GridUI::get_human_move(const bgf::Player<char>& player) {
	int x, y;
	std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and column: ";
	if (!(std::cin >> x >> y)) {
		discard_input();
		return std::nullopt;
	}
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	return bgf::Move<char>(x, y, player.get_symbol());
}

#include "4x4.h"
#include "common.h"
#include <cstdlib>
#include <iostream>
#include <limits>

FourByFourBoard::FourByFourBoard() : PlacementBoard(4, 4) {
	// Starting positions: each player begins with four tokens.
	board[0][0] = 'X';
	board[0][2] = 'X';
	board[3][1] = 'X';
	board[3][3] = 'X';
	board[0][1] = 'O';
	board[0][3] = 'O';
	board[3][0] = 'O';
	board[3][2] = 'O';
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
	if (!move.has_origin()) return false;

	int origin_x = move.get_origin()->first;
	int origin_y = move.get_origin()->second;
	int x = move.get_x();
	int y = move.get_y();

	if (!in_bounds(origin_x, origin_y) || !in_bounds(x, y)) return false;
	if (board[origin_x][origin_y] != move.get_symbol()) return false;
	if (std::abs(x - origin_x) + std::abs(y - origin_y) != 1) return false;
	if (board[x][y] != BLANK) return false;

	if (!PlacementBoard::update_board(move)) return false;

	board[origin_x][origin_y] = BLANK;

	return true;
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
	std::vector<bgf::Move<char>> moves;
	const int steps[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
	for (int r = 0; r < rows; r++)
		for (int c = 0; c < columns; c++) {
			if (board[r][c] != symbol) continue;
			for (const auto& s : steps) {
				int nr = r + s[0], nc = c + s[1];
				if (in_bounds(nr, nc) && board[nr][nc] == BLANK)
					moves.emplace_back(nr, nc, symbol, r, c);
			}
		}
	return moves;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
	return has_run(board, player.get_symbol(), 3);
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
	// When get_valid_moves return empty vector
	char other = player.get_symbol() == 'X' ? 'O' : 'X';
	return !is_win(player) && get_valid_moves(other).empty();
}

bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
	if (!move.has_origin()) return false;
	int origin_x = move.get_origin()->first;
	int origin_y = move.get_origin()->second;
	int x = move.get_x();
	int y = move.get_y();
	if (!in_bounds(origin_x, origin_y) || !in_bounds(x, y)) return false;
	if (board[x][y] != move.get_symbol() || board[origin_x][origin_y] != BLANK) return false;
	board[origin_x][origin_y] = move.get_symbol();
	board[x][y] = BLANK;
	n_moves--;
	return true;
}

std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
	return std::make_unique<FourByFourBoard>(*this);
}

double FourByFourAI::evaluate(bgf::Board<char>& sim_board) const {
	const Grid& g = sim_board.get_board_matrix();
	if (has_run(g, symbol, 3)) return 1000;
	if (has_run(g, opponent, 3)) return -1000;
	return count_runs(g, symbol, 2) - count_runs(g, opponent, 2);
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourUI::setup_players() {
	std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
	char symbols[2] = { sym1, sym2 };
	for (int i = 0; i < 2; i++) {
		std::string label = std::string("Player ") + symbols[i];
		std::string name = prompt_player_name(label);
		bgf::PlayerType type = prompt_player_type(label);
		if (type == bgf::PlayerType::AI)
			players[i] = std::make_shared<FourByFourAI>(name, symbols[i], symbols[1 - i], 4);
		else if (type == bgf::PlayerType::RANDOM)
			players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
		else
			players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
	}
	return players;
}

std::optional<bgf::Move<char>> FourByFourUI::get_human_move(const bgf::Player<char>& player) {
	int fx, fy, x, y;
	std::cout << player.get_name() << " (" << player.get_symbol() << "), enter from row and column, then to row and column: ";
	if (!(std::cin >> fx >> fy >> x >> y)) {
		discard_input();
		return std::nullopt;
	}
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	return bgf::Move<char>(x, y, player.get_symbol(), fx, fy);
}

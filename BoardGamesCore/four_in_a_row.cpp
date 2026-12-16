#include "four_in_a_row.h"
#include <cstdint>
#include <iostream>
#include <limits>


bool FourInARowBoard::_is_full_col(int y) const {
	return board[0][y] != BLANK;
}


int FourInARowBoard::_get_x_from_y(int y) const {
	for (int x = rows - 1; x >= 0; x--)
		if (board[x][y] == BLANK)
			return x;
	return -1;
}


bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
	int y = move.get_y();
	if (y < 0 || y >= columns || _is_full_col(y)) return false;
	board[_get_x_from_y(y)][y] = move.get_symbol();
	n_moves++;
	return true;
}


bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
	return has_run(board, player.get_symbol(), 4);
}


bool FourInARowBoard::is_lose(const bgf::Player<char>& player) const {
	char sym = (player.get_symbol() == 'X') ? 'O' : 'X';
	return has_run(board, sym, 4);
}


bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
	if (!is_full()) return false;
	return !(is_win(player) || is_lose(player));
}


bool FourInARowBoard::undo_move(const bgf::Move<char>& move) {
	int y = move.get_y();
	if (y < 0 || y >= columns) return false;
	int x = _get_x_from_y(y) + 1;
	char sym = move.get_symbol();
	if (!in_bounds(x, y) || sym != board[x][y] || !(sym == 'X' || sym == 'O')) return false;
	board[x][y] = BLANK;
	n_moves--;
	return true;
}


std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
	std::vector<bgf::Move<char>> moves;
	for (int y = 0; y < columns; y++)
		if (!_is_full_col(y))
			moves.emplace_back(_get_x_from_y(y), y, symbol);
	return moves;
}


std::unique_ptr<bgf::Board<char>> FourInARowBoard::clone() const {
	return std::make_unique<FourInARowBoard>(*this);
}


std::optional<bgf::Move<char>> FourInARowUI::get_human_move(const bgf::Player<char>& player) {
	int y;
	std::cout << player.get_name() << " (" << player.get_symbol() << "), enter column: ";
	if (!(std::cin >> y)) {
		discard_input();
		return std::nullopt;
	}
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	return bgf::Move<char>(0, y, player.get_symbol());
}


std::shared_ptr<bgf::Player<char>> FourInARowUI::make_ai(const std::string& name, char symbol, char opponent) const {
	return std::make_shared<FourInARowMinimaxPlayer>(name, symbol, opponent);
}


double FourInARowMinimaxPlayer::evaluate(bgf::Board<char>& sim_board) const {
	uint8_t char_map[256];
	std::fill(std::begin(char_map), std::end(char_map), 2);
	char_map[static_cast<uint8_t>(BLANK)] = 0;
	char_map[static_cast<uint8_t>(this->symbol)] = 1;

	uint8_t b[6][7];
	double score = 0;

	for (int r = 0; r < 6; r++) {
		for (int c = 0; c < 7; c++) {
			uint8_t val = char_map[static_cast<uint8_t>(sim_board.get_cell(r, c))];
			b[r][c] = val;
			if (val == 1) score += HEAT_MAP[r][c] * 2;
			else if (val == 2) score -= HEAT_MAP[r][c] * 2;
		}
	}

	// Horizontal
	for (int r = 0; r < 6; ++r) {
		for (int c = 0; c < 4; ++c) {
			int code = b[r][c] + 3 * b[r][c + 1] + 9 * b[r][c + 2] + 27 * b[r][c + 3];
			score += WINDOW_SCORES[code];
		}
	}

	// Vertical
	for (int r = 0; r < 3; ++r) {
		for (int c = 0; c < 7; ++c) {
			int code = b[r][c] + 3 * b[r + 1][c] + 9 * b[r + 2][c] + 27 * b[r + 3][c];
			score += WINDOW_SCORES[code];
		}
	}

	// Positive diagonal
	for (int r = 0; r < 3; ++r) {
		for (int c = 0; c < 4; ++c) {
			int code = b[r][c] + 3 * b[r + 1][c + 1] + 9 * b[r + 2][c + 2] + 27 * b[r + 3][c + 3];
			score += WINDOW_SCORES[code];
		}
	}

	// Negative diagonal
	for (int r = 3; r < 6; ++r) {
		for (int c = 0; c < 4; ++c) {
			int code = b[r][c] + 3 * b[r - 1][c + 1] + 9 * b[r - 2][c + 2] + 27 * b[r - 3][c + 3];
			score += WINDOW_SCORES[code];
		}
	}

	return score;
}

#include "4x4.h"
#include "common.h"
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

	if (board[origin_x][origin_y] != move.get_symbol()) return false;
	if (!in_bounds(x, y)) return false;
	if (x != origin_x && y != origin_y) return false;
	if (board[x][y] != BLANK) return false;

	if (!PlacementBoard::update_board(move)) return false;

	board[origin_x][origin_y] = BLANK;

	return true;
}

// std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
// }

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
	return has_run(board, player.get_symbol(), 3);
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
	// When get_valid_moves return empty vector
	return false;
}

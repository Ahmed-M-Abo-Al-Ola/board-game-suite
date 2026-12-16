#include "four_in_a_row.h"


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


bool FourInARowBoard::game_is_over(const bgf::Player<char>& player) const {
	if (has_run(board, player.get_symbol(), 4)) return true;
	char sym = (player.get_symbol() == 'X') ? 'O' : 'X';
	if (has_run(board, sym, 4)) return true;
	return is_full();
}


bool FourInARowBoard::undo_move(const bgf::Move<char>& move) {
	int x = move.get_x(), y = move.get_y();
	char sym = move.get_symbol();
	if (!in_bounds(x, y) || sym != board[x][y] || !(sym == 'X' || sym == 'O')) return false;
	board[x][y] = BLANK;
	n_moves--;
	return true;
}


std::unique_ptr<bgf::Board<char>> FourInARowBoard::clone() const {
	return std::make_unique<FourInARowBoard>(*this);
}

#include "sus.h"


int SUSBoard::_alternate(int x, int y, int d, int c) const {
	int x_cur = x + (c * DIRS[d][0]), y_cur = y + (c * DIRS[d][1]);
	char prev = board[x][y];
	int len = 0;
	while (in_bounds(x_cur, y_cur)) {
		char cur = board[x_cur][y_cur];
		if (cur == prev || cur == BLANK) return 0;
		prev = cur;
		x_cur += c * DIRS[d][0];
		y_cur += c * DIRS[d][1];
		len++;
	}
	return len;
}


bool SUSBoard::_has_sus(int x, int y, int d) const {
	int fwd = _alternate(x, y, d, 1);
	int bwd = _alternate(x, y, d, -1);

	if (board[x][y] == 'U') {
		return fwd == 1 && bwd == 1;
	}
	if (board[x][y] == 'S') {
		return (fwd == 2 && bwd == 0) || (bwd == 2 && fwd == 0);
	}
	return false;
}


int SUSBoard::_count_sus(int x, int y) const {
	int res = 0;
	for (int d = 0; d < 4; d++) 
		if (_has_sus(x, y, d)) res++;
	return res;
}


SUSBoard::SUSBoard() : PlacementBoard(3, 3) {}


bool SUSBoard::update_board(const bgf::Move<char>& move) {
	char sym = move.get_symbol();
	if ((sym != 'S' && sym != 'U') || !PlacementBoard::update_board(move)) return false;
	scores[sym == 'U'] += _count_sus(move.get_x(), move.get_y());
	return true;
}


bool SUSBoard::game_is_over(const bgf::Player<char>&) const {
	return is_full();
}


bool SUSBoard::is_win(const bgf::Player<char>& player) const {
	char sym = player.get_symbol();
	return is_full() && get_score(sym) > get_score(sym == 'S' ? 'U' : 'S');
}


bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
	char sym = player.get_symbol();
	return is_full() && get_score(sym) < get_score(sym == 'S' ? 'U' : 'S');
}


bool SUSBoard::is_draw(const bgf::Player<char>&) const {
	return is_full() && scores[0] == scores[1];
}


bool SUSBoard::undo_move(const bgf::Move<char>& move) {
	int x = move.get_x(), y = move.get_y();
	char sym = move.get_symbol();
	if (!in_bounds(x, y) || sym != board[x][y] || (sym != 'S' && sym != 'U')) return false;
	scores[sym == 'U'] -= _count_sus(x, y);
	return PlacementBoard::undo_move(move);
}


std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
	return std::make_unique<SUSBoard>(*this);
}


int SUSBoard::get_score(char symbol) const {
	return symbol == 'S' ? scores[0] : symbol == 'U' ? scores[1] : 0;
}


std::shared_ptr<bgf::Player<char>> SUSUI::make_ai(const std::string& name, char symbol, char opponent) const {
	return std::make_shared<SUSMinimaxPlayer>(name, symbol, opponent);
}


double SUSMinimaxPlayer::evaluate(bgf::Board<char>& sim_board) const {
	if (sim_board.is_win(*this)) return 100000;
	if (sim_board.is_lose(*this)) return -100000;
	if (sim_board.is_draw(*this)) return 0;
	const SUSBoard& sus = dynamic_cast<const SUSBoard&>(sim_board);
	return sus.get_score(symbol) - sus.get_score(opponent.get_symbol());
}

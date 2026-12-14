#include "sus.h"


bool SUSBoard::_alternate(int x, int y, int d, int c) const {
	int x_cur = x + (c * DIRS[d][0]), y_cur = y + (c * DIRS[d][1]);
	char prev = board[x][y];
	while (in_bounds(x_cur, y_cur)) {
		char cur = board[x_cur][y_cur];
		if (cur == prev || cur == BLANK) return false;
		prev = cur;
		x_cur += c * DIRS[d][0];
		y_cur += c * DIRS[d][1];
	}
	return true;
}


bool SUSBoard::_has_sus(int x, int y, int d) const {
	return _alternate(x, y, d, 1) && _alternate(x, y, d, -1);
}


int SUSBoard::_count_sus(int x, int y) const {
	int res = 0;
	for (int d = 0; d < 4; d++) 
		if (_has_sus(x, y, d)) res++;
	return res;
}


SUSBoard::SUSBoard() : PlacementBoard(3, 3) {}


bool SUSBoard::update_board(const bgf::Move<char>& move) {
	int x = move.get_x(), y = move.get_y();
	if (!in_bounds(x, y) || board[x][y] == BLANK) return false;
	board[x][y] = move.get_symbol();
	scores[n_moves & 2] += _count_sus(x, y);
	n_moves++;
	return true;
}

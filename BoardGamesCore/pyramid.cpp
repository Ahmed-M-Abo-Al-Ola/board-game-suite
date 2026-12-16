#include "common.h"
#include "pyramid.h"

PyramidBoard::PyramidBoard() : PlacementBoard(3, 5) {
  	int invalid_moves[6][2] = {{0, 0}, {0, 1}, {0, 3}, {0, 4}, {1, 0}, {1, 4}};

   	// fill it with '.' so it can't be a valid move. not BLANK
   	for (int i = 0; i < 6; i++) {
  		board[invalid_moves[i][0]][invalid_moves[i][1]] = '.';
   }
}


bool PyramidBoard::is_win(const bgf::Player<char> &player) const {
  return has_run(board, player.get_symbol(), 3);
}

bool PyramidBoard::is_draw(const bgf::Player<char> &player) const {
  return is_full() && !is_win(player);
}

double PyramidAI::evaluate(bgf::Board<char>& sim_board) const {
	const Grid& g = sim_board.get_board_matrix();
	if (has_run(g, symbol, 3)) return 1000;
	if (has_run(g, opponent, 3)) return -1000;
	return count_runs(g, symbol, 2) - count_runs(g, opponent, 2);
}
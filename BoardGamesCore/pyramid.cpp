#include "common.h"
#include "obstacles.h"

ObstaclesBoard::ObstaclesBoard() : PlacementBoard(3, 5) {
  	int invalid_moves[6][2] = {{0, 0}, {0, 1}, {0, 3}, {0, 4}, {1, 0}, {1, 4}};

   	// fill it with '.' so it can't be a valid move. not BLANK
   	for (int i = 0; i < 6; i++) {
  		board[invalid_moves[i]][0] = '.';
   		board[invalid_moves[i]][1] = '.';
   }
}

bool ObstaclesBoard::update_board(const bgf::Move<char> &move) {
  	if (!PlacementBoard::update_board(move))
    	return false;

	return true;
}

bool ObstaclesBoard::is_win(const bgf::Player<char> &player) const {
  return has_run(board, player.get_symbol(), 3);
}

bool ObstaclesBoard::is_draw(const bgf::Player<char> &player) const {
  return is_full() && !is_win(player);
}

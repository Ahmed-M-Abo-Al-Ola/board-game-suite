#include "obstacles.h"
#include "common.h"
#include <random>

ObstaclesBoard::ObstaclesBoard() : PlacementBoard(6, 6), n_moves(0), n_blank(6*6) {}

bool ObstaclesBoard::update_board(const bgf::Move<char> &move) {
	if (!PlacementBoard::update_board(move)) return false;
	n_moves++; 
	n_blank--;

	int obstacles = 0;
	if (n_moves % 2 == 0) {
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

std::vector<bgf::Move<char>> ObstaclesBoard::get_valid_moves(char symbol) const {
	return PlacementBoard::get_valid_moves(symbol);
}

bool ObstaclesBoard::is_win(const bgf::Player<char> &player) const {
	return has_run(board, player.get_symbol(), 4);
}

bool ObstaclesBoard::is_draw(const bgf::Player<char> &player) const {
	return is_full() && !is_win(player);
}

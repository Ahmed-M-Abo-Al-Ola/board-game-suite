#include "diamond.h"
#include <cstdlib>


DiamondBoard::DiamondBoard() : PlacementBoard(5, 5) {
	int mid = rows / 2;
	for (int r = 0; r < rows; r++)
		for (int c = 0; c < columns; c++)
			if (std::abs(r - mid) + std::abs(c - mid) > mid) board[r][c] = WALL;
}


bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
	char sym = player.get_symbol();
	for (int d3 = 0; d3 < 4; d3++)
		for (int d4 = 0; d4 < 4; d4++)
			if (d3 != d4 && count_runs(board, sym, 3, d3) > 0 && count_runs(board, sym, 4, d4) > 0)
				return true;
	return false;
}


bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
	return is_full() && !is_win(player);
}


bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
	int x = move.get_x(), y = move.get_y();
	char sym = move.get_symbol();
	if (!in_bounds(x, y) || sym == BLANK || sym == WALL || board[x][y] != sym) return false;
	board[x][y] = BLANK;
	n_moves--;
	return true;
}


std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
	return std::make_unique<DiamondBoard>(*this);
}


std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondUI::setup_players() {
	std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
	char symbols[2] = { sym1, sym2 };

	for (int i = 0; i < 2; i++) {
		char sym = symbols[i];
		std::string label = std::string("Player ") + sym;
		std::string name = prompt_player_name(label);
		bgf::PlayerType type = prompt_player_type(label);

		if (type == bgf::PlayerType::AI)
			players[i] = std::make_shared<DiamondMinimaxPlayer>(name, sym, symbols[1 - i]);
		else if (type == bgf::PlayerType::RANDOM)
			players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, sym);
		else
			players[i] = std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
	}
	return players;
}


double DiamondMinimaxPlayer::line_score(const Grid& g, char sym) {
	double score = 0;
	int rows = (int)g.size(), cols = (int)g[0].size();
	for (int len = 3; len <= 4; len++) {
		for (int d = 0; d < 4; d++) {
			for (int r = 0; r < rows; r++) {
				for (int c = 0; c < cols; c++) {
					int mine = 0;
					bool open = true;
					for (int k = 0; k < len && open; k++) {
						int rr = r + DIRS[d][0] * k, cc = c + DIRS[d][1] * k;
						if (rr < 0 || rr >= rows || cc < 0 || cc >= cols) open = false;
						else if (g[rr][cc] == sym) mine++;
						else if (g[rr][cc] != BLANK) open = false;
					}
					if (open && mine > 0) score += mine * mine;
				}
			}
		}
	}
	return score;
}


double DiamondMinimaxPlayer::evaluate(bgf::Board<char>& sim_board) const {
	double end_score = 100000 - sim_board.get_n_moves();
	if (sim_board.is_win(*this)) return end_score;
	if (sim_board.is_win(opponent)) return -end_score;
	if (sim_board.is_draw(*this)) return 0;
	const Grid& g = sim_board.get_board_matrix();
	return line_score(g, symbol) - line_score(g, opponent.get_symbol());
}

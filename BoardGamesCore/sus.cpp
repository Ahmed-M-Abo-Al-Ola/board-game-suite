#include "sus.h"


int SUSBoard::_alternate(int x, int y, int d, int c) const {
	int x_cur = x + (c * DIRS[d][0]), y_cur = y + (c * DIRS[d][1]);
	char prev = board[x][y];
	int len = 0;
	while (in_bounds(x_cur, y_cur)) {
		char cur = board[x_cur][y_cur];
		if (cur == prev || cur == BLANK) return false;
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
	int x = move.get_x(), y = move.get_y();
	if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
	board[x][y] = move.get_symbol();
	scores[n_moves % 2] += _count_sus(x, y);
	n_moves++;
	return true;
}


bool SUSBoard::game_is_over(const bgf::Player<char>& player) const {
	return is_full();
}


bool SUSBoard::is_win(const bgf::Player<char>& player) const {
	if (!game_is_over(player)) return false;
	if (player.get_symbol() == 'S') {
		return scores[0] > scores[1];
	} else if (player.get_symbol() == 'U') {
		return scores[1] > scores[0];
	} else {
		return false;
	}
}


bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
	if (!game_is_over(player)) return false;
	if (player.get_symbol() == 'S') {
		return scores[0] < scores[1];
	}
	else if (player.get_symbol() == 'U') {
		return scores[1] < scores[0];
	}
	else {
		return false;
	}
}


bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
	return game_is_over(player) && (scores[0] == scores[1]);
}


bool SUSBoard::undo_move(const bgf::Move<char>& move) {
	int x = move.get_x(), y = move.get_y();
	char sym = move.get_symbol();
	if (!in_bounds(x, y) || sym != board[x][y] || !(sym == 'S' || sym == 'U')) return false;
	n_moves--;
	scores[n_moves % 2] -= _count_sus(x, y);
	board[x][y] = BLANK;
	return true;
}


std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
	std::vector<bgf::Move<char>> legal_moves;
	for (int x = 0; x < 3; x++) 
		for (int y = 0; y < 3; y++) 
			if (board[x][y] == BLANK) 
				legal_moves.emplace_back(x, y, symbol);
	return legal_moves;
}


std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
	return std::make_unique<SUSBoard>(*this);
}


std::array<int, 2> SUSBoard::get_scores() const {
	return scores;
}


std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSUI::setup_players() {
	std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
	char symbols[2] = { sym1, sym2 };

	for (int i = 0; i < 2; i++) {
		char sym = symbols[i];
		std::string label = std::string("Player ") + sym;
		std::string name = prompt_player_name(label);
		bgf::PlayerType type = prompt_player_type(label);

		if (type == bgf::PlayerType::AI) 
			players[i] = std::make_shared<SUSMinimaxPlayer>(name, sym, 9, symbols[1 - i]);
		else if (type == bgf::PlayerType::RANDOM)
			players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, sym);
		else
			players[i] = std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
	}
	return players;
}


double SUSMinimaxPlayer::evaluate(bgf::Board<char>& sim_board) const {
	if (this->symbol == 'S') {
		if (sim_board.is_win(*this)) return 100000;
		if (sim_board.is_lose(*this)) return -100000;
		if (sim_board.is_draw(*this)) return 0;
		auto scores = dynamic_cast<SUSBoard&>(sim_board).get_scores();
		return scores[0] - scores[1];
	} else {
		if (sim_board.is_win(*this)) return 100000;
		if (sim_board.is_lose(*this)) return -100000;
		if (sim_board.is_draw(*this)) return 0;
		auto scores = dynamic_cast<SUSBoard&>(sim_board).get_scores();
		return scores[1] - scores[0];
	}
}

#include "misere.h"


MisereBoard::MisereBoard() : PlacementBoard(3, 3) {}


bool MisereBoard::is_win(const bgf::Player<char>&) const {
	return false;
}


bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
	return has_run(board, player.get_symbol(), 3);
}


bool MisereBoard::is_draw(const bgf::Player<char>& player) const {
	return is_full() && !is_lose(player);
}


std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const {
	return std::make_unique<MisereBoard>(*this);
}


std::shared_ptr<bgf::Player<char>> MisereUI::make_ai(const std::string& name, char symbol, char opponent) const {
	return std::make_shared<MisereMinimaxPlayer>(name, symbol, opponent);
}


double MisereMinimaxPlayer::evaluate(bgf::Board<char>& sim_board) const {
	double end_score = 100000 - sim_board.get_n_moves();
	if (sim_board.is_lose(*this)) return -end_score;
	if (sim_board.is_lose(opponent)) return end_score;
	return 0;
}

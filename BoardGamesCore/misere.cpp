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


bool MisereBoard::undo_move(const bgf::Move<char>& move) {
	int x = move.get_x(), y = move.get_y();
	if (!in_bounds(x, y) || move.get_symbol() == BLANK || board[x][y] != move.get_symbol()) return false;
	board[x][y] = BLANK;
	n_moves--;
	return true;
}


std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const {
	return std::make_unique<MisereBoard>(*this);
}


std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereUI::setup_players() {
	std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
	char symbols[2] = { sym1, sym2 };

	for (int i = 0; i < 2; i++) {
		char sym = symbols[i];
		std::string label = std::string("Player ") + sym;
		std::string name = prompt_player_name(label);
		bgf::PlayerType type = prompt_player_type(label);

		if (type == bgf::PlayerType::AI)
			players[i] = std::make_shared<MisereMinimaxPlayer>(name, sym, symbols[1 - i]);
		else if (type == bgf::PlayerType::RANDOM)
			players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, sym);
		else
			players[i] = std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
	}
	return players;
}


double MisereMinimaxPlayer::evaluate(bgf::Board<char>& sim_board) const {
	double end_score = 100000 - sim_board.get_n_moves();
	if (sim_board.is_lose(*this)) return -end_score;
	if (sim_board.is_lose(opponent)) return end_score;
	return 0;
}

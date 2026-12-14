#include "minimax_player.h"

MinimaxPlayer::MinimaxPlayer(bgf::Board<char>& sim_board, int depth, std::string name, char symbol, char opp_symbol) : 
	bgf::Player<char>(name, symbol, bgf::PlayerType::AI), sim_board(sim_board), depth(depth), opponent_symbol(opp_symbol) {}


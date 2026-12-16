#include "5x5.h"

FiveByFiveBoard::FiveByFiveBoard() : PlacementBoard(5, 5) {}
int FiveByFiveBoard::lead(char symbol) const {
    char other = (symbol == 'X') ? 'O' : 'X';
    return count_runs(board, symbol, 3) - count_runs(board, other, 3);
}
bool FiveByFiveBoard::finished() const {
    return n_moves == rows * columns - 1;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    return finished() && lead(player.get_symbol()) > 0;
}
bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    return finished() && lead(player.get_symbol()) < 0;
}
bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    return finished() && lead(player.get_symbol()) == 0;
}
std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    return std::make_unique<FiveByFiveBoard>(*this);
}

FiveByFiveAI::FiveByFiveAI(std::string name, char symbol, char opp_symbol)
    : MinimaxPlayer(name, symbol, AI_DEPTH, opp_symbol) {}

double FiveByFiveAI::evaluate(bgf::Board<char>& sim_board) const {
    const Grid& g = sim_board.get_board_matrix();
    return count_runs(g, symbol, 3) - count_runs(g, opponent.get_symbol(), 3);
}
FiveByFiveUI::FiveByFiveUI() : GridUI('X', 'O') {}

std::shared_ptr<bgf::Player<char>> FiveByFiveUI::make_ai(const std::string& name, char symbol, char opponent) const {
    return std::make_shared<FiveByFiveAI>(name, symbol, opponent);
}

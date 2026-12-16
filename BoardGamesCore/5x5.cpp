#include "five_by_five.h"

namespace {
const int AI_DEPTH = 3;  
}
FiveByFiveBoard::FiveByFiveBoard() : PlacementBoard(5, 5) {}
int FiveByFiveBoard::lead(char symbol) const {
    char other = (symbol == 'X') ? 'O' : 'X';
    return count_runs(board, symbol, 3) - count_runs(board, other, 3);
}
bool FiveByFiveBoard::finished() const {
    return n_moves == rows * columns - 1;
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK) return false;
    board[x][y] = BLANK;
    n_moves--;
    return true;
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

FiveByFiveAI::FiveByFiveAI(std::string name, char symbol, char opponent, int depth)
    : MinimaxPlayer(name, symbol, depth, opponent), opponent(opponent) {}

double FiveByFiveAI::evaluate(bgf::Board<char>& sim_board) const {
    const Grid& g = sim_board.get_board_matrix();
    return count_runs(g, symbol, 3) - count_runs(g, opponent, 3);
}
FiveByFiveUI::FiveByFiveUI() : GridUI('X', 'O') {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = { sym1, sym2 };

    for (int i = 0; i < 2; i++) {
        char mine = symbols[i];
        char theirs = symbols[1 - i];
        std::string label = std::string("Player ") + mine;
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::AI)
            players[i] = std::make_shared<FiveByFiveAI>(name, mine, theirs, AI_DEPTH);
        else if (type == bgf::PlayerType::RANDOM)
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, mine);
        else
            players[i] = std::make_shared<bgf::Player<char>>(name, mine, bgf::PlayerType::HUMAN);
    }
    return players;
}

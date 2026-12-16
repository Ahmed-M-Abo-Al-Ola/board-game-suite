#include "word.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <optional>
#include <set>
#include <string>

namespace {
std::set<std::string> load_words() {
    std::set<std::string> words;
    std::ifstream file("dic.txt");
    std::string word;
    while (file >> word) {
        for (char& c : word) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        words.insert(word);
    }
    return words;
}

const std::set<std::string>& dictionary() {
    static const std::set<std::string> words = load_words();
    return words;
}

}

WordBoard::WordBoard() : PlacementBoard(3, 3) {}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    char letter = move.get_symbol();
    if (letter < 'A' || letter > 'Z') return false;
    return PlacementBoard::update_board(move);
}

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK) return false;
    board[x][y] = BLANK;
    n_moves--;
    return true;
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (const auto& cell : PlacementBoard::get_valid_moves(symbol))
        for (char letter = 'A'; letter <= 'Z'; ++letter)
            moves.emplace_back(cell.get_x(), cell.get_y(), letter);
    return moves;
}

bool WordBoard::is_win(const bgf::Player<char>&) const {
    std::vector<std::string> lines;
    for (int i = 0; i < 3; ++i) {
        lines.push_back(std::string{ board[i][0], board[i][1], board[i][2] });
        lines.push_back(std::string{ board[0][i], board[1][i], board[2][i] });
    }
    lines.push_back(std::string{ board[0][0], board[1][1], board[2][2] });
    lines.push_back(std::string{ board[0][2], board[1][1], board[2][0] });

    for (const std::string& line : lines) {
        std::string backwards(line.rbegin(), line.rend());
        if (dictionary().count(line) || dictionary().count(backwards)) return true;
    }
    return false;
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return is_full() && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}
namespace {
const int AI_DEPTH = 3;
}

WordAI::WordAI(std::string name, char symbol, char opponent, int depth, bool moves_first)
    : MinimaxPlayer(name, symbol, depth, opponent), moves_first(moves_first) {}

double WordAI::evaluate(bgf::Board<char>& sim_board) const {
    if (!sim_board.is_win(*this)) return 0;   // no word (yet): neutral
    bool first_moved_last = (sim_board.get_n_moves() % 2 == 1);
    bool i_moved_last = (first_moved_last == moves_first);
    return i_moved_last ? 100 : -100;
}


WordUI::WordUI() : GridUI('1', '2') {
    if (dictionary().empty())
        display_message("dic.txt not found: no word can win. Run the program from the folder that holds dic.txt.");
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = { sym1, sym2 };

    for (int i = 0; i < 2; i++) {
        char mine = symbols[i];
        char theirs = symbols[1 - i];
        std::string label = std::string("Player ") + mine;
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::AI)
            players[i] = std::make_shared<WordAI>(name, mine, theirs, AI_DEPTH, i == 0);
        else if (type == bgf::PlayerType::RANDOM)
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, mine);
        else
            players[i] = std::make_shared<bgf::Player<char>>(name, mine, bgf::PlayerType::HUMAN);
    }
    return players;
}

std::optional<bgf::Move<char>> WordUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    std::cout << player.get_name() << ", enter row, column and a letter: ";
    if (!(std::cin >> x >> y >> letter)) {
        discard_input();
        return std::nullopt;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return bgf::Move<char>(x, y, static_cast<char>(std::toupper(static_cast<unsigned char>(letter))));
}

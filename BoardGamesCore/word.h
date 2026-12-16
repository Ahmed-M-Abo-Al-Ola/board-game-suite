#pragma once
#include "common.h"
#include "minimax_player.h"

class WordBoard : public PlacementBoard {
public:
    WordBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
};

class WordAI : public MinimaxPlayer {
private:
    bool moves_first;

public:
    WordAI(std::string name, char symbol, char opponent, int depth, bool moves_first);

    double evaluate(bgf::Board<char>& sim_board) const override;
};

class WordUI : public GridUI {
public:
    WordUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

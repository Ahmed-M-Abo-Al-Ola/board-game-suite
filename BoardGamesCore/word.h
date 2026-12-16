#pragma once
#include "minimax_player.h"

class WordBoard : public PlacementBoard {
public:
    WordBoard();

    bool update_board(const bgf::Move<char>& move) override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
};

class WordAI : public MinimaxPlayer {
private:
    static const int AI_DEPTH = 3;
    bool moves_first;

public:
    WordAI(std::string name, char symbol, char opp_symbol);

    double evaluate(bgf::Board<char>& sim_board) const override;
};

class WordUI : public GridUI {
protected:
    std::shared_ptr<bgf::Player<char>> make_ai(const std::string& name, char symbol, char opponent) const override;

public:
    WordUI();
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

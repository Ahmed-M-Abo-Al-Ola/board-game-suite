#pragma once

#include "common.h"

class WordBoard : public PlacementBoard {
public:
    WordBoard();

    bool update_board(const bgf::Move<char>& move) override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
};

class WordUI : public GridUI {
public:
    WordUI();

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

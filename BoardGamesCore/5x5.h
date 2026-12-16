#pragma once
#include "common.h"
#include "minimax_player.h"

class FiveByFiveBoard : public PlacementBoard {
private:
    int lead(char symbol) const;
    bool finished() const;

public:
    FiveByFiveBoard();

    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
};

class FiveByFiveAI : public MinimaxPlayer {
private:
    char opponent;

public:
    FiveByFiveAI(std::string name, char symbol, char opponent, int depth);

    double evaluate(bgf::Board<char>& sim_board) const override;
};

class FiveByFiveUI : public GridUI {
public:
    FiveByFiveUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
};

#pragma once
#include "minimax_player.h"

class FiveByFiveBoard : public PlacementBoard {
private:
    int lead(char symbol) const;
    bool finished() const;

public:
    FiveByFiveBoard();

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
};

class FiveByFiveAI : public MinimaxPlayer {
private:
    static const int AI_DEPTH = 3;

public:
    FiveByFiveAI(std::string name, char symbol, char opp_symbol);

    double evaluate(bgf::Board<char>& sim_board) const override;
};

class FiveByFiveUI : public GridUI {
protected:
    std::shared_ptr<bgf::Player<char>> make_ai(const std::string& name, char symbol, char opponent) const override;

public:
    FiveByFiveUI();
};

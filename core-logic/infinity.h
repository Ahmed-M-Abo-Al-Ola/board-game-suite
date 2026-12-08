#pragma once
#include "common.h"
#include <queue>
#include <utility>

class InfinityBoard : public PlacementBoard {
private:
    std::queue<std::pair<int, int>> marks;

public:
    InfinityBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
};

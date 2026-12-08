#pragma once
#include "common.h"

class MemoryBoard : public PlacementBoard {
public:
    MemoryBoard();
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    Grid get_display_matrix() const override;
};

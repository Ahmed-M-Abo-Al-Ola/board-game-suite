#include "memory.h"

MemoryBoard::MemoryBoard() : PlacementBoard(3, 3) {}
bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
    return has_run(board, player.get_symbol(), 3);
}
bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
    return is_full() && !is_win(player);
}
Grid MemoryBoard::get_display_matrix() const {
    bool over = is_full() || has_run(board, 'X', 3) || has_run(board, 'O', 3);
    if (over) return board;
    return Grid(rows, std::vector<char>(columns, BLANK));
}

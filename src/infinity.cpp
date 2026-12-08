#include "infinity.h"

InfinityBoard::InfinityBoard() : PlacementBoard(3, 3) {}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    if (!PlacementBoard::update_board(move)) return false;
    marks.push({ move.get_x(), move.get_y() });
    if (n_moves >= 7 && !has_runs(board, move.get_symbol(), 3)) {
        board[marks.front().first][marks.front().second] = BLANK;
        marks.pop();
    }
    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    return has_runs(board, player.get_symbol(), 3);
}

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const {
    return false;
}

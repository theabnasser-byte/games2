#include "Pyramid_TicTacToe.h"
#include "LineUtils.h"
#include <cstdlib>

using namespace std;

PyramidTicTacToeBoard::PyramidTicTacToeBoard() : bgf::Board<char>(3, 5, ' ') {}

// Row 0 -> column 2 only, row 1 -> columns 1..3, row 2 -> columns 0..4
bool PyramidTicTacToeBoard::playable(int r, int c) const {
    return in_bounds(r, c) && abs(c - 2) <= r;
}

bool PyramidTicTacToeBoard::update_board(const bgf::Move<char>& m) {
    int r = m.get_x(), c = m.get_y();
    if (!playable(r, c) || board[r][c] != ' ') return false;

    board[r][c] = m.get_symbol();
    ++n_moves;
    return true;
}

bool PyramidTicTacToeBoard::is_win(const bgf::Player<char>& p) const {
    return has_three_in_row(board, p.get_symbol());   // unused cells stay ' ', so they never match
}

// Draw = nobody won and there is no free cell left.
bool PyramidTicTacToeBoard::is_draw(const bgf::Player<char>& p) const {
    return !is_win(p) && get_valid_moves(p.get_symbol()).empty();
}

vector<bgf::Move<char>> PyramidTicTacToeBoard::get_valid_moves(char s) const {
    vector<bgf::Move<char>> moves;
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 5; ++c)
            if (playable(r, c) && board[r][c] == ' ')
                moves.emplace_back(r, c, s);
    return moves;
}

unique_ptr<bgf::Board<char>> PyramidTicTacToeBoard::clone() const {
    return make_unique<PyramidTicTacToeBoard>(*this);
}

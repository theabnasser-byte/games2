#include "Misere_Tic_Tac_Toe.h"
#include "LineUtils.h"

using namespace std;

MisereBoard::MisereBoard() : bgf::Board<char>(3, 3, EMPTY) {}

bool MisereBoard::update_board(const bgf::Move<char>& m) {
    int r = m.get_x(), c = m.get_y();
    if (!in_bounds(r, c) || board[r][c] != EMPTY) return false;

    board[r][c] = m.get_symbol();
    ++n_moves;
    return true;
}

// Nobody "wins" by making a line, they lose instead (the engine then announces the opponent).
bool MisereBoard::is_win(const bgf::Player<char>&) const {
    return false;
}

bool MisereBoard::is_lose(const bgf::Player<char>& p) const {
    return has_three_in_row(board, p.get_symbol());
}

// Draw = board is full and the last player did not make a line.
bool MisereBoard::is_draw(const bgf::Player<char>& p) const {
    return !is_lose(p) && get_valid_moves(p.get_symbol()).empty();
}

vector<bgf::Move<char>> MisereBoard::get_valid_moves(char s) const {
    vector<bgf::Move<char>> moves;
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            if (board[r][c] == EMPTY)
                moves.emplace_back(r, c, s);
    return moves;
}

unique_ptr<bgf::Board<char>> MisereBoard::clone() const {
    return make_unique<MisereBoard>(*this);
}

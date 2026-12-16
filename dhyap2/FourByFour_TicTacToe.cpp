#include "FourByFour_TicTacToe.h"
#include "LineUtils.h"
#include <cstdlib>

using namespace std;

FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4, 4, ' ') {
    // X on the two top rows, O on the two bottom rows (first and last column)
    for (int r = 0; r < 4; ++r)
        board[r][0] = board[r][3] = (r < 2 ? 'X' : 'O');
}

bool FourByFourBoard::update_board(const bgf::Move<char>& m) {
    if (!m.has_origin()) return false;

    char s  = m.get_symbol();
    int r   = m.get_x(),       c  = m.get_y();         // destination
    int fr  = *m.get_from_x(), fc = *m.get_from_y();   // source

    if (s != 'X' && s != 'O') return false;
    if (!in_bounds(r, c) || !in_bounds(fr, fc)) return false;
    if (abs(fr - r) + abs(fc - c) != 1) return false;       // exactly one step
    if (board[fr][fc] != s || board[r][c] != ' ') return false;

    board[fr][fc] = ' ';
    board[r][c] = s;
    ++n_moves;
    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& p) const {
    return has_three_in_row(board, p.get_symbol());
}

// Draw = nobody won and the next player is completely blocked.
bool FourByFourBoard::is_draw(const bgf::Player<char>& p) const {
    char opponent = (p.get_symbol() == 'X') ? 'O' : 'X';
    return !is_win(p) && get_valid_moves(opponent).empty();
}

vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char s) const {
    static const int dirs[4][2] = { {1, 0}, {-1, 0}, {0, 1}, {0, -1} };
    vector<bgf::Move<char>> moves;

    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c) {
            if (board[r][c] != s) continue;
            for (auto& d : dirs) {
                int nr = r + d[0], nc = c + d[1];
                if (in_bounds(nr, nc) && board[nr][nc] == ' ')
                    moves.emplace_back(nr, nc, s, r, c);   // to (nr,nc) from (r,c)
            }
        }
    return moves;
}

unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return make_unique<FourByFourBoard>(*this);
}

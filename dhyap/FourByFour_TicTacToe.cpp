#include "FourByFour_TicTacToe.h"
#include <iostream>
#include <algorithm>
#include <cmath>

using namespace std;

// helper, don't touch
static bool checkCollinear(int dr1, int dc1, int dr2, int dc2) {
    return dr1 * dc2 == dc1 * dr2;
}

FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4, 4, ' ') {
    // init positions for x and o
    xPieces = { {0, 0}, {0, 3}, {1, 0}, {1, 3} };
    oPieces = { {2, 0}, {2, 3}, {3, 0}, {3, 3} };

    for (auto p : xPieces) {
        board[p.first][p.second] = 'X';
    }

    for (auto p : oPieces) {
        board[p.first][p.second] = 'O';
    }
}

bool FourByFourBoard::is_win(const bgf::Player<char>& p) const {
    // TODO: optimize this later if it's too slow
    return line_of_three(p.get_symbol() == 'X' ? xPieces : oPieces);
}

bool FourByFourBoard::line_of_three(const vector<pair<int, int>>& p) const {
    for (auto a : p) {
        for (auto b : p) {
            for (auto c : p) {
                if (a == b || a == c || b == c) continue;
                int dr1 = b.first - a.first;
                int dc1 = b.second - a.second;
                int dr2 = c.first - a.first;
                int dc2 = c.second - a.second;
                if (checkCollinear(dr1, dc1, dr2, dc2)) return true;
            }
        }
    }
    return false;
}

bool FourByFourBoard::update_board(const bgf::Move<char>& m) {
    int r = m.get_x();
    int c = m.get_y();
    char s = m.get_symbol();

    if (r < 0 || r >= 4 || c < 0 || c >= 4 || !m.has_origin()) return false;

    int fr = *m.get_from_x();
    int fc = *m.get_from_y();

    if (fr < 0 || fr >= 4 || fc < 0 || fc >= 4 || board[r][c] != ' ') return false;

    auto& pList = (s == 'X' ? xPieces : oPieces);
    auto it = find(pList.begin(), pList.end(), make_pair(fr, fc));

    if (it == pList.end() || board[fr][fc] != s) return false;
    if (abs(fr - r) + abs(fc - c) != 1) return false;

    board[fr][fc] = ' ';
    board[r][c] = s;
    *it = { r, c };
    ++n_moves;

    return true;
}

bool FourByFourBoard::has_legal_move(char s) const {
    const auto& pList = (s == 'X' ? xPieces : oPieces);
    vector<pair<int, int>> dirs = { {1, 0}, {-1, 0}, {0, 1}, {0, -1} };

    for (auto q : pList) {
        for (auto d : dirs) {
            int r = q.first + d.first;
            int col = q.second + d.second;
            if (r >= 0 && r < 4 && col >= 0 && col < 4 && board[r][col] == ' ') {
                return true;
            }
        }
    }
    return false;
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& p) const {
    return !is_win(p) && !has_legal_move(p.get_symbol());
}

bool FourByFourBoard::game_is_over(const bgf::Player<char>& p) const {
    return is_win(p) || is_draw(p);
}

vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char s) const {
    vector<bgf::Move<char>> v;
    const auto& pList = (s == 'X' ? xPieces : oPieces);
    vector<pair<int, int>> dirs = { {1, 0}, {-1, 0}, {0, 1}, {0, -1} };

    for (auto q : pList) {
        for (auto d : dirs) {
            int r = q.first + d.first;
            int c = q.second + d.second;
            if (r >= 0 && r < 4 && c >= 0 && c < 4 && board[r][c] == ' ') {
                v.emplace_back(r, c, s, q.first, q.second);
            }
        }
    }
    return v;
}

unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return make_unique<FourByFourBoard>(*this);
}
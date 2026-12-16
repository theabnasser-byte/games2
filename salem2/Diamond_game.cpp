#include "Diamond_Tic_Tac_Toe.h"
#include <cstdlib>

using namespace std;

namespace {

// A straight run of cells owned by one player, remembering which direction it goes in.
struct Segment {
    int direction;
    vector<pair<int, int>> cells;
};

// Every run of exactly `len` consecutive cells that all belong to `symbol`.
vector<Segment> find_segments(const vector<vector<char>>& b, char symbol, int len) {
    static const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
    int rows = static_cast<int>(b.size());
    int cols = static_cast<int>(b[0].size());
    vector<Segment> found;

    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c)
            for (int d = 0; d < 4; ++d) {
                Segment seg{ d, {} };
                for (int k = 0; k < len; ++k) {
                    int rr = r + k * dirs[d][0], cc = c + k * dirs[d][1];
                    if (rr < 0 || rr >= rows || cc < 0 || cc >= cols || b[rr][cc] != symbol) break;
                    seg.cells.emplace_back(rr, cc);
                }
                if (static_cast<int>(seg.cells.size()) == len) found.push_back(seg);
            }
    return found;
}

bool share_a_cell(const Segment& a, const Segment& b) {
    for (auto& x : a.cells)
        for (auto& y : b.cells)
            if (x == y) return true;
    return false;
}

} // namespace

DiamondBoard::DiamondBoard() : bgf::Board<char>(5, 5, WALL) {
    for (int r = 0; r < 5; ++r)
        for (int c = 0; c < 5; ++c)
            if (playable(r, c)) board[r][c] = EMPTY;
}

// Diamond shape: distance from the centre (2,2) is at most 2.
bool DiamondBoard::playable(int r, int c) const {
    return in_bounds(r, c) && abs(r - 2) + abs(c - 2) <= 2;
}

bool DiamondBoard::update_board(const bgf::Move<char>& m) {
    int r = m.get_x(), c = m.get_y();
    if (!playable(r, c) || board[r][c] != EMPTY) return false;

    board[r][c] = m.get_symbol();
    ++n_moves;
    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char>& p) const {
    auto threes = find_segments(board, p.get_symbol(), 3);
    auto fours  = find_segments(board, p.get_symbol(), 4);

    for (auto& three : threes)
        for (auto& four : fours)
            if (three.direction != four.direction && share_a_cell(three, four))
                return true;
    return false;
}

// Draw = nobody won and there is no free cell left.
bool DiamondBoard::is_draw(const bgf::Player<char>& p) const {
    return !is_win(p) && get_valid_moves(p.get_symbol()).empty();
}

vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char s) const {
    vector<bgf::Move<char>> moves;
    for (int r = 0; r < 5; ++r)
        for (int c = 0; c < 5; ++c)
            if (playable(r, c) && board[r][c] == EMPTY)
                moves.emplace_back(r, c, s);
    return moves;
}

unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return make_unique<DiamondBoard>(*this);
}

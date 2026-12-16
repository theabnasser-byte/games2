#include "pyramid_tictactoe.h"
#include <iostream>
using namespace std;
PyramidTicTacToeBoard::PyramidTicTacToeBoard() :bgf::Board<char>(3, 5, ' ') {}
bool PyramidTicTacToeBoard::playable(int r, int c) const {
	return (r == 0 && c == 2) || (r == 1 && c >= 1 && c <= 3) || (r == 2 && c >= 0 && c <= 4);
}
bool PyramidTicTacToeBoard::update_board(const bgf::Move<char>& m) {
	int r = m.get_x(), c = m.get_y(); if (r < 0 || r >= 3 || c < 0 || c >= 5 || !playable(r, c) || board[r][c] != ' ') return false;
	board[r][c] = m.get_symbol();++n_moves;return  true;
}
bool PyramidTicTacToeBoard::three_line(char s) const {
	vector<pair<int, int>>  cells = { {0,2},{1,1},{1,2},{1,3},{2,0},{2,1},{2,2},{2,3},{2,4} };
	for (auto a : cells)for (auto b : cells)for (auto c : cells) {
		if (a == b || a == c || b == c)continue;
		int dr1 = b.first - a.first, dc1 = b.second - a.second, dr2 = c.first - a.first, dc2 = c.second - a.second;
		if (dr1 * dc2 != dc1 * dr2)continue;
		if (board[a.first][a.second] == s && board[b.first][b.second] == s && board[c.first][c.second] == s)return true;
	}
	return false;
}
bool PyramidTicTacToeBoard::is_win(const bgf::Player<char>& p) const { return three_line(p.get_symbol()); }
bool PyramidTicTacToeBoard::is_draw(const bgf::Player<char>& p) const {
	if (is_win(p))return false; for (int r = 0;r < 3;r++)for (int c = 0;c < 5;c++)if (playable(r, c) && board[r][c] == ' ')return false;return true;
}
bool PyramidTicTacToeBoard::game_is_over(const bgf::Player<char>& p) const { return is_win(p) || is_draw(p); }
vector<bgf::Move<char>> PyramidTicTacToeBoard::get_valid_moves(char s) const {
	vector<bgf::Move<char>> v;for (int r = 0;r < 3;r++)for (int c = 0;c < 5;c++)if (playable(r, c) && board[r][c] == ' ')v.emplace_back(r, c, s);return v;
}
unique_ptr<bgf::Board<char>> PyramidTicTacToeBoard::clone()  const { return make_unique<PyramidTicTacToeBoard>(*this); }

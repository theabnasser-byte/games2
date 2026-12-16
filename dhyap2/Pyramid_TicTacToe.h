#pragma once
#include "BoardGame_Framework.h"

// Pyramid Tic-Tac-Toe: 3 rows with 1, 3 and 5 playable cells.
// Win by getting 3 in a row (horizontal, vertical or diagonal).
class PyramidTicTacToeBoard : public bgf::Board<char> {
    bool playable(int r, int c) const;
public:
    PyramidTicTacToeBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
};

#pragma once
#include "BoardGame_Framework.h"

// Misere Tic-Tac-Toe: normal 3x3 board, but whoever makes 3 in a row LOSES.
class MisereBoard : public bgf::Board<char> {
    static constexpr char EMPTY = ' ';
public:
    MisereBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
};

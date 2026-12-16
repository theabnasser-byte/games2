#pragma once
#include "BoardGame_Framework.h"

// 4x4 Tic-Tac-Toe: each player has 4 pieces, moves one piece one step
// (up/down/left/right) per turn, and wins by lining up 3 pieces.
class FourByFourBoard : public bgf::Board<char> {
public:
    FourByFourBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
};

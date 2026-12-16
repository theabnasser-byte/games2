#pragma once
#include "BoardGame_Framework.h"

// Diamond Tic-Tac-Toe: 13 playable cells in a diamond inside a 5x5 grid ('#' = not playable).
// Win by making a line of 3 AND a line of 4 (different directions) that cross each other.
class DiamondBoard : public bgf::Board<char> {
    static constexpr char EMPTY = ' ';
    static constexpr char WALL  = '#';
    bool playable(int r, int c) const;
public:
    DiamondBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
};

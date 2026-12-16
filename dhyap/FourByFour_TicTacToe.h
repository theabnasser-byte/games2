#pragma once
#include "BoardGame_Framework.h"
#include <vector>
#include <utility>

class FourByFourBoard : public bgf::Board<char> {
    std::vector<std::pair<int,int>> xPieces, oPieces;
    bool line_of_three(const std::vector<std::pair<int,int>>& pieces) const;
    bool has_legal_move(char symbol) const;
public:
    FourByFourBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool game_is_over(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
};

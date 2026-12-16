#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class FiveByFiveBoard : public bgf::Board<char> {
    int count3(char s) const;
public:
    FiveByFiveBoard() : bgf::Board<char>(5, 5, ' ') {}
    bool update_board(const bgf::Move<char>& m) override;
    bool is_win(const bgf::Player<char>& p) const override;
    bool is_draw(const bgf::Player<char>&) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char s) const override;
};

class FiveByFiveUI : public bgf::ConsoleUI<char> {
public:
    FiveByFiveUI() : bgf::ConsoleUI<char>(3) {}
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& p) override;
};

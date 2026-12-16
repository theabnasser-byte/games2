#pragma once
#include "BoardGame_Framework.h"
#include <unordered_set>
#include <string>
#include <vector>
#include <array>
#include <memory>
#include <optional>

class WordXOBoard : public bgf::Board<char> {
    std::unordered_set<std::string> dict;
public:
    WordXOBoard(std::string f = "dic.txt");
    bool update_board(const bgf::Move<char>& m) override;
    bool is_win(const bgf::Player<char>&) const override;
    bool is_draw(const bgf::Player<char>& p) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char) const override;
};

class WordXOUI : public bgf::ConsoleUI<char> {
public:
    WordXOUI() : bgf::ConsoleUI<char>(3) {}
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& p) override;
};
#pragma once
#include "BoardGame_Framework.h"

using namespace std;
using namespace bgf;

class FourInARowBoard : public Board<char> {
public:
    FourInARowBoard();

    bool update_board(const Move<char>& move) override;
    bool undo_move(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;

    unique_ptr<Board<char>> clone() const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};

class FourInARowAIPlayer : public Player<char> {
public:
    FourInARowAIPlayer(string name, char symbol);

    optional<Move<char>> choose_move() override;
};

class FourInARowConsoleUI : public ConsoleUI<char> {
public:
    FourInARowConsoleUI();

    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};
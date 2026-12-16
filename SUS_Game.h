#pragma once
#include "BoardGame_Framework.h"

using namespace std;
using namespace bgf;

class SUSBoard : public Board<char> {
private:
    int score_S = 0;
    int score_U = 0;

public:
    SUSBoard();

    bool update_board(const Move<char>& move) override;
    bool undo_move(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_lose(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;

    unique_ptr<Board<char>> clone() const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};

class SUSAIPlayer : public Player<char> {
public:
    SUSAIPlayer(string name, char symbol);

    optional<Move<char>> choose_move() override;
};

class SUSConsoleUI : public ConsoleUI<char> {
public:
    SUSConsoleUI();

    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};
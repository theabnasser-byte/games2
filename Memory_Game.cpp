#include "Memory_Game.h"
#include <iostream>

using namespace std;
using namespace bgf;

MemoryBoard::MemoryBoard() : Board<char>(3, 3, ' ') {
}

vector<vector<char>> MemoryBoard::get_display_matrix() const {
    vector<vector<char>> hidden = board;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (hidden[i][j] != ' ') {
                hidden[i][j] = '-';
            }
        }
    }
    return hidden;
}

bool MemoryBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (x < 0 || x >= 3 || y < 0 || y >= 3 || board[x][y] != ' ') {
        return false;
    }

    board[x][y] = sym;
    n_moves++;
    return true;
}

bool MemoryBoard::is_win(const Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; i++) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s)
            return true;
    }

    for (int j = 0; j < 3; j++) {
        if (board[0][j] == s && board[1][j] == s && board[2][j] == s)
            return true;
    }

    if (board[0][0] == s && board[1][1] == s && board[2][2] == s)
        return true;

    if (board[0][2] == s && board[1][1] == s && board[2][0] == s)
        return true;

    return false;
}

bool MemoryBoard::is_draw(const Player<char>& player) const {
    if (n_moves == 9 && !is_win(player)) {
        return true;
    }
    return false;
}

vector<Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                moves.push_back(Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}

MemoryConsoleUI::MemoryConsoleUI() : ConsoleUI<char>(3) {
}

array<shared_ptr<Player<char>>, 2> MemoryConsoleUI::setup_players() {
    string name1 = prompt_player_name("Player X");
    PlayerType type1 = prompt_player_type("Player X");
    shared_ptr<Player<char>> p1;

    if (type1 == PlayerType::HUMAN) {
        p1 = make_shared<Player<char>>(name1, 'X', PlayerType::HUMAN);
    } else {
        p1 = make_shared<RandomPlayer<char>>(name1, 'X');
    }

    string name2 = prompt_player_name("Player O");
    PlayerType type2 = prompt_player_type("Player O");
    shared_ptr<Player<char>> p2;

    if (type2 == PlayerType::HUMAN) {
        p2 = make_shared<Player<char>>(name2, 'O', PlayerType::HUMAN);
    } else {
        p2 = make_shared<RandomPlayer<char>>(name2, 'O');
    }

    return { p1, p2 };
}

optional<Move<char>> MemoryConsoleUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), enter row and col (0 to 2): ";
    cin >> x >> y;

    while (cin.fail() || x < 0 || x > 2 || y < 0 || y > 2) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Wrong input! Enter two numbers from 0 to 2: ";
        cin >> x >> y;
    }

    return Move<char>(x, y, player.get_symbol());
}
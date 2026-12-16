#include "InfinityGame.h"
#include <iostream>
#include <limits>
using namespace std;
using namespace bgf;

InfinityBoard::InfinityBoard() : Board<char>(3, 3, ' ') {}

bool InfinityBoard::update_board(const Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    char s = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != ' ') return false;

    board[x][y] = s;
    last_x = x; last_y = y;
    history.push_back({ x, y });
    n_moves++;

    if (history.size() > 6) {
        int oldX = history.front().first;
        int oldY = history.front().second;
        board[oldX][oldY] = ' ';
        history.pop_front();
    }
    return true;
}

bool InfinityBoard::is_win(const Player<char>& p) const {
    char s = p.get_symbol();
    if (last_x == -1 || board[last_x][last_y] != s) return false;

    int x = last_x, y = last_y;
    if (board[x][0] == s && board[x][1] == s && board[x][2] == s) return true;
    if (board[0][y] == s && board[1][y] == s && board[2][y] == s) return true;
    if (x == y && board[0][0] == s && board[1][1] == s && board[2][2] == s) return true;
    if (x + y == 2 && board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;
    return false;
}

bool InfinityBoard::is_draw(const Player<char>&) const { return false; }

vector<Move<char>> InfinityBoard::get_valid_moves(char s) const {
    vector<Move<char>> moves;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == ' ') moves.push_back(Move<char>(i, j, s));
    return moves;
}

InfinityUI::InfinityUI() : ConsoleUI<char>(3) {}

array<shared_ptr<Player<char>>, 2> InfinityUI::setup_players() {
    array<shared_ptr<Player<char>>, 2> p;
    string name;
    int type;
    for (int i = 0; i < 2; i++) {
        cout << "Enter player " << (i == 0 ? "X" : "O") << " name: ";
        getline(cin >> ws, name);
        cout << "1. Human  2. Random computer: ";
        cin >> type;
        while (type != 1 && type != 2) { cout << "Choose 1 or 2: "; cin >> type; }
        char s = (i == 0 ? 'X' : 'O');
        if (type == 1) p[i] = make_shared<Player<char>>(name, s, PlayerType::HUMAN);
        else p[i] = make_shared<RandomPlayer<char>>(name, s);
    }
    return p;
}

optional<Move<char>> InfinityUI::get_human_move(const Player<char>& p) {
    int x, y;
    cout << p.get_name() << " (" << p.get_symbol() << "), enter row and column: ";
    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        cout << "Invalid coordinates. Try again: ";
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return Move<char>(x, y, p.get_symbol());
}
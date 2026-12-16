#include "WordXO_Game.h"
#include <fstream>
#include <iostream>

char big(char c) { return (c >= 'a' && c <= 'z') ? c - 32 : c; }

WordXOBoard::WordXOBoard(std::string f) : bgf::Board<char>(3, 3, ' ') {
    std::ifstream in(f); std::string w;
    while (in >> w) if (w.size() == 3) {
        for (int i = 0; i < 3; i++) w[i] = big(w[i]);
        dict.insert(w);
    }
}

bool WordXOBoard::update_board(const bgf::Move<char>& m) {
    int x = m.get_x(), y = m.get_y(); char c = big(m.get_symbol());
    if (x < 0 || x > 2 || y < 0 || y > 2 || board[x][y] != ' ' || c < 'A' || c > 'Z') return false;
    board[x][y] = c; n_moves++; return true;
}

bool WordXOBoard::is_win(const bgf::Player<char>&) const {
    std::string l[8] = {
        {board[0][0],board[0][1],board[0][2]}, {board[1][0],board[1][1],board[1][2]}, {board[2][0],board[2][1],board[2][2]},
        {board[0][0],board[1][0],board[2][0]}, {board[0][1],board[1][1],board[2][1]}, {board[0][2],board[1][2],board[2][2]},
        {board[0][0],board[1][1],board[2][2]}, {board[0][2],board[1][1],board[2][0]}
    };
    for (int i = 0; i < 8; i++) {
        std::string s = l[i], r = { s[2], s[1], s[0] };
        if (s.find(' ') == std::string::npos && (dict.count(s) || dict.count(r))) return true;
    }
    return false;
}

bool WordXOBoard::is_draw(const bgf::Player<char>& p) const { return n_moves == 9 && !is_win(p); }

std::vector<bgf::Move<char>> WordXOBoard::get_valid_moves(char) const {
    std::vector<bgf::Move<char>> v;
    for (int r = 0; r < 3; r++) for (int c = 0; c < 3; c++) if (board[r][c] == ' ')
        for (char ch = 'A'; ch <= 'Z'; ch++) v.push_back(bgf::Move<char>(r, c, ch));
    return v;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordXOUI::setup_players() {
    auto mk = [&](std::string lbl, char sym) {
        std::string n = prompt_player_name(lbl); int t;
        std::cout << "1.Human 2.Random: "; std::cin >> t;
        if (t == 2) return std::static_pointer_cast<bgf::Player<char>>(std::make_shared<bgf::RandomPlayer<char>>(n, sym));
        return std::make_shared<bgf::Player<char>>(n, sym, bgf::PlayerType::HUMAN);
        };
    return { mk("P1", '1'), mk("P2", '2') };
}

std::optional<bgf::Move<char>> WordXOUI::get_human_move(const bgf::Player<char>& p) {
    int x, y; char c; std::cout << p.get_name() << " (r c ch): "; std::cin >> x >> y >> c;
    return bgf::Move<char>(x, y, c);
}
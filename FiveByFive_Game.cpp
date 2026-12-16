#include "FiveByFive_Game.h"
#include <iostream>

bool FiveByFiveBoard::update_board(const bgf::Move<char>& m) {
    int x = m.get_x(), y = m.get_y(); char s = m.get_symbol();
    if (n_moves >= 24 || x < 0 || x > 4 || y < 0 || y > 4 || board[x][y] != ' ') return false;
    board[x][y] = s; n_moves++; return true;
}

int FiveByFiveBoard::count3(char s) const {
    int c = 0, dx[4] = {0, 1, 1, 1}, dy[4] = {1, 0, 1, -1};
    for (int r = 0; r < 5; r++) for (int col = 0; col < 5; col++) for (int d = 0; d < 4; d++) {
        int r2 = r + 2 * dx[d], c2 = col + 2 * dy[d];
        if (r2 >= 0 && r2 < 5 && c2 >= 0 && c2 < 5 &&
            board[r][col] == s && board[r + dx[d]][col + dy[d]] == s && board[r2][c2] == s) c++;
    }
    return c;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& p) const {
    if (n_moves < 24) return false;
    char me = p.get_symbol(), opp = (me == 'X') ? 'O' : 'X';
    return count3(me) > count3(opp);
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == 24 && count3('X') == count3('O');
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char s) const {
    std::vector<bgf::Move<char>> v;
    if (n_moves >= 24) return v;
    for (int r = 0; r < 5; r++) for (int c = 0; c < 5; c++)
        if (board[r][c] == ' ') v.push_back(bgf::Move<char>(r, c, s));
    return v;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveUI::setup_players() {
    auto mk = [&](std::string lbl, char sym) {
        std::string n = prompt_player_name(lbl); int t;
        std::cout << "1.Human 2.Random: "; std::cin >> t;
        if (t == 2) return std::static_pointer_cast<bgf::Player<char>>(std::make_shared<bgf::RandomPlayer<char>>(n, sym));
        return std::make_shared<bgf::Player<char>>(n, sym, bgf::PlayerType::HUMAN);
    };
    return { mk("P1 (X)", 'X'), mk("P2 (O)", 'O') };
}

std::optional<bgf::Move<char>> FiveByFiveUI::get_human_move(const bgf::Player<char>& p) {
    int x, y; std::cout << p.get_name() << " [" << p.get_symbol() << "] (r c): "; std::cin >> x >> y;
    return bgf::Move<char>(x, y, p.get_symbol());
}

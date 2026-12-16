#include "Misere_Tic_Tac_Toe.h"
#include <memory>
#include <vector>
using namespace std;

MisereBoard::MisereBoard() : bgf::Board<char>(3, 3, EMPTY) {}

bool MisereBoard::update_board(const bgf::Move<char>& m) {
    int r=m.get_x(), c=m.get_y();
    if (!in_bounds(r,c) || board[r][c]!=EMPTY) return false;
    board[r][c]=m.get_symbol(); ++n_moves; return true;
}

bool MisereBoard::has_line(char s) const {
    for(int i=0;i<3;++i)
        if((board[i][0]==s && board[i][1]==s && board[i][2]==s) ||
           (board[0][i]==s && board[1][i]==s && board[2][i]==s)) return true;
    return (board[0][0]==s && board[1][1]==s && board[2][2]==s) ||
           (board[0][2]==s && board[1][1]==s && board[2][0]==s);
}
bool MisereBoard::is_win(const bgf::Player<char>&) const { return false; }
bool MisereBoard::is_lose(const bgf::Player<char>& p) const { return has_line(p.get_symbol()); }
bool MisereBoard::is_draw(const bgf::Player<char>&) const { return n_moves==9 && !has_line('X') && !has_line('O'); }
vector<bgf::Move<char>> MisereBoard::get_valid_moves(char s) const {
    vector<bgf::Move<char>> moves;
    for(int r=0;r<3;++r) for(int c=0;c<3;++c) if(board[r][c]==EMPTY) moves.emplace_back(r,c,s);
    return moves;
}
unique_ptr<bgf::Board<char>> MisereBoard::clone() const { return make_unique<MisereBoard>(*this); }

#include "Diamond_Tic_Tac_Toe.h"
#include <memory>
#include <utility>
#include <vector>
using namespace std;

DiamondBoard::DiamondBoard() : bgf::Board<char>(5,5,'#') {
    for(int r=0;r<5;++r) for(int c=0;c<5;++c) if(playable(r,c)) board[r][c]=EMPTY;
}
bool DiamondBoard::playable(int r,int c) const {
    static const int lo[5]={2,1,0,1,2}, hi[5]={2,3,4,3,2};
    return r>=0 && r<5 && c>=lo[r] && c<=hi[r];
}
bool DiamondBoard::update_board(const bgf::Move<char>& m) {
    int r=m.get_x(), c=m.get_y();
    if(!playable(r,c) || board[r][c]!=EMPTY) return false;
    board[r][c]=m.get_symbol(); ++n_moves; return true;
}
bool DiamondBoard::has_diamond_win(char s) const {
    struct Segment { int dr,dc; vector<pair<int,int>> cells; };
    vector<Segment> threes,fours; const int dirs[4][2]={{0,1},{1,0},{1,1},{1,-1}};
    for(int r=0;r<5;++r) for(int c=0;c<5;++c) for(auto& d:dirs) for(int len:{3,4}) {
        Segment seg{d[0],d[1],{}}; bool ok=true;
        for(int k=0;k<len;++k){int rr=r+k*d[0],cc=c+k*d[1]; if(!playable(rr,cc)||board[rr][cc]!=s){ok=false;break;} seg.cells.push_back({rr,cc});}
        if(ok) (len==3?threes:fours).push_back(seg);
    }
    for(const auto& a:threes) for(const auto& b:fours){
        if(a.dr==b.dr && a.dc==b.dc) continue; int shared=0;
        for(auto x:a.cells) for(auto y:b.cells) if(x==y) ++shared;
        if(shared==1) return true;
    } return false;
}
bool DiamondBoard::is_win(const bgf::Player<char>& p) const {return has_diamond_win(p.get_symbol());}
bool DiamondBoard::is_draw(const bgf::Player<char>&) const {return n_moves==13;}
vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char s) const {
    vector<bgf::Move<char>> moves; for(int r=0;r<5;++r) for(int c=0;c<5;++c) if(playable(r,c)&&board[r][c]==EMPTY) moves.emplace_back(r,c,s); return moves;
}
vector<vector<char>> DiamondBoard::get_display_matrix() const {return board;}
unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {return make_unique<DiamondBoard>(*this);}

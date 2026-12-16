#include "fourbyfour_tictactoe.h"
#include "pyramid_tictactoe.h"
#include <iostream>
#include <limits>
using namespace std;

class ConsoleOnlyUI : public bgf::ConsoleUI<char> {
    bool moving;
public:
    explicit ConsoleOnlyUI(bool needs_origin) :bgf::ConsoleUI<char>(3), moving(needs_origin) {}
    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override {
        array<shared_ptr<bgf::Player<char>>, 2> ps;
        for (int i = 0;i < 2;i++) {
            char sym = i ? 'O' : 'X';
            cout << "Player " << i + 1 << " symbol " << sym << "\n";
            auto  type = this->prompt_player_type("player");
            auto name = this->prompt_player_name("player");
            if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI)
                ps[i] = make_shared<bgf::RandomPlayer<char>>(name, sym);
            else ps[i] = make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
        }return ps;
    }
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& p) override {
        int r, c, fr, fc;
        if (moving) {
            cout << p.get_name() << " (" << p.get_symbol() << ") enter FROM row col then TO row col (0-based): ";
            if (!(cin >> fr >> fc >> r >> c)) { cin.clear();cin.ignore(numeric_limits<streamsize>::max(), '\n');return nullopt; }
            return bgf::Move<char>(r, c, p.get_symbol(), fr, fc);
        }
        cout << p.get_name() << " (" << p.get_symbol() << ") enter row col (0  -   based): ";
        if (!(cin >> r >> c)) { cin.clear();cin.ignore(numeric_limits<streamsize>::max(), '\n');return nullopt; }
        return bgf::Move<char>(r, c, p.get_symbol());
    }
};
void run_four() { auto b = make_shared<FourByFourBoard>();auto ui = make_shared<ConsoleOnlyUI>(true);auto p = ui->setup_players();bgf::GameEngine<char> g(b, p, ui);g.run(); }
void run_pyramid() { auto b = make_shared<PyramidTicTacToeBoard>();auto ui = make_shared<ConsoleOnlyUI>(false);auto p = ui->setup_players();bgf::GameEngine<char> g(b, p, ui);g.run(); }
int main() { while (true) { cout << "\n=== Console Board Games === \n1. 4x4 Tic-Tac-Toe\n2. Pyramid Tic-Tac-Toe\n0. Exit\nChoice: ";int c;if (!(cin >> c)) { cin.clear();cin.ignore(numeric_limits<streamsize>::max(), '\n');continue; }if (c == 0)break;if (c == 1)run_four();else if (c == 2)run_pyramid();else cout << "Invalid choice.\n"; } }

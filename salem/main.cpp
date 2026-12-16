#include "Misere_Tic_Tac_Toe.h"
#include "Diamond_Tic_Tac_Toe.h"
#include <iostream>
#include <limits>
#include <memory>
using namespace std;

// Console-only player setup and game launching; no GUI files.
class GamesConsoleUI : public bgf::ConsoleUI<char> {
public:
    using bgf::ConsoleUI<char>::ConsoleUI;

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override {
        array<shared_ptr<bgf::Player<char>>, 2> players;
        for (int i = 0; i < 2; ++i) {
            char symbol = (i == 0) ? 'X' : 'O';
            cout << "\nPlayer " << i + 1 << " (" << symbol << ")\n";
            bgf::PlayerType type = this->prompt_player_type("player");
            string name = this->prompt_player_name("player");
            if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI)
                players[i] = make_shared<bgf::RandomPlayer<char>>(name, symbol);
            else
                players[i] = make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        return players;
    }

    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override {
        int row, col;
        cout << player.get_name() << " (" << player.get_symbol()
             << "), enter row and column: ";
        if (!(cin >> row >> col)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nullopt;
        }
        return bgf::Move<char>(row, col, player.get_symbol());
    }
};

void play_misere() {
    auto board = make_shared<MisereBoard>();
    auto ui = make_shared<GamesConsoleUI>(3);
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_diamond() {
    auto board = make_shared<DiamondBoard>();
    auto ui = make_shared<GamesConsoleUI>(3);
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        cout << "\n===== Games assigned to ID ending 74 =====\n"
             << "1. Misere Tic-Tac-Toe\n"
             << "2. Diamond Tic-Tac-Toe\n"
             << "0. Exit\nChoose: ";
        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        if (choice == 0) break;
        if (choice == 1) play_misere();
        else if (choice == 2) play_diamond();
        else cout << "Invalid option.\n";
    }
    return 0;
}

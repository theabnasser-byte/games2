#include "Misere_Tic_Tac_Toe.h"
#include "Diamond_Tic_Tac_Toe.h"
#include <limits>

using namespace std;

// One console UI for both games: players are set up the same way and moves are typed as "row col".
class GameConsoleUI : public bgf::ConsoleUI<char> {
public:
    GameConsoleUI() : bgf::ConsoleUI<char>(3) {}

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override {
        array<shared_ptr<bgf::Player<char>>, 2> players;
        for (int i = 0; i < 2; ++i) {
            char symbol = (i == 0) ? 'X' : 'O';
            cout << "Player " << i + 1 << " (" << symbol << ")\n";
            auto type = prompt_player_type("player");
            auto name = prompt_player_name("player");

            if (type == bgf::PlayerType::HUMAN)
                players[i] = make_shared<bgf::Player<char>>(name, symbol, type);
            else   // RANDOM and AI both use the framework's RandomPlayer
                players[i] = make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        return players;
    }

    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& p) override {
        int r = 0, c = 0;
        cout << p.get_name() << " (" << p.get_symbol() << ") enter row col (0-based): ";

        if (!(cin >> r >> c)) {   // bad input -> engine will say "Invalid move"
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nullopt;
        }
        return bgf::Move<char>(r, c, p.get_symbol());
    }
};

// Works for any board type: build the pieces and hand them to the framework's GameEngine.
template <typename BoardType>
void play() {
    auto board = make_shared<BoardType>();
    auto ui = make_shared<GameConsoleUI>();
    bgf::GameEngine<char> engine(board, ui->setup_players(), ui);
    engine.run();
}

int main() {
    while (true) {
        cout << "\n===== Games assigned to ID ending 74 =====\n"
             << "1. Misere Tic-Tac-Toe\n"
             << "2. Diamond Tic-Tac-Toe\n"
             << "0. Exit\nChoose: ";

        int choice;
        if (!(cin >> choice)) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;
        else if (choice == 1) play<MisereBoard>();
        else if (choice == 2) play<DiamondBoard>();
        else cout << "Invalid option.\n";
    }
}

#include "FourByFour_TicTacToe.h"
#include "Pyramid_TicTacToe.h"
#include <limits>

using namespace std;

// One console UI for both games. Only the way a human types a move differs:
//   piece_moving = true  -> "FROM row col, TO row col"  (4x4)
//   piece_moving = false -> "row col"                   (Pyramid)
class GameConsoleUI : public bgf::ConsoleUI<char> {
    bool piece_moving;

public:
    explicit GameConsoleUI(bool piece_moving)
        : bgf::ConsoleUI<char>(3), piece_moving(piece_moving) {}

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
        int r = 0, c = 0, fr = 0, fc = 0;
        cout << p.get_name() << " (" << p.get_symbol() << ") enter ";

        if (piece_moving) {
            cout << "FROM row col then TO row col (0-based): ";
            cin >> fr >> fc >> r >> c;
        } else {
            cout << "row col (0-based): ";
            cin >> r >> c;
        }

        if (!cin) {   // bad input -> engine will say "Invalid move"
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nullopt;
        }
        if (piece_moving) return bgf::Move<char>(r, c, p.get_symbol(), fr, fc);
        return bgf::Move<char>(r, c, p.get_symbol());
    }
};

// Works for any board type: build the pieces and hand them to the framework's GameEngine.
template <typename BoardType>
void play(bool piece_moving) {
    auto board = make_shared<BoardType>();
    auto ui = make_shared<GameConsoleUI>(piece_moving);
    bgf::GameEngine<char> engine(board, ui->setup_players(), ui);
    engine.run();
}

int main() {
    while (true) {
        cout << "\n=== Console Board Games ===\n"
             << "1. 4x4 Tic-Tac-Toe\n"
             << "2. Pyramid Tic-Tac-Toe\n"
             << "0. Exit\nChoice: ";

        int choice;
        if (!(cin >> choice)) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;
        else if (choice == 1) play<FourByFourBoard>(true);
        else if (choice == 2) play<PyramidTicTacToeBoard>(false);
        else cout << "Invalid choice.\n";
    }
}

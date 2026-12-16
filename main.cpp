#include <iostream>
#include <limits>
#include "BoardGame_Framework.h"
#include "Memory_Game.h"
#include "SUS_Game.h"
#include "FourInARow_Game.h"
#include "FiveByFive_Game.h"
#include "WordXO_Game.h"
#include "Misere_Tic_Tac_Toe.h"
#include "Diamond_Tic_Tac_Toe.h"
#include "FourByFour_TicTacToe.h"
#include "Pyramid_TicTacToe.h"
#include "InfinityGame.h"
#include "Numerical_TicTacToe.h"

using namespace std;
using namespace bgf;

class FourByFourConsoleUI : public ConsoleUI<char> {
public:
    FourByFourConsoleUI() : ConsoleUI<char>(3) {}

    optional<Move<char>> get_human_move(const Player<char>& player) override {
        int fr, fc, tr, tc;
        cout << "\n" << player.get_name() << " (" << player.get_symbol()
             << "), enter from_row from_col to_row to_col (0 to 3): ";
        cin >> fr >> fc >> tr >> tc;

        while (cin.fail() || fr < 0 || fr > 3 || fc < 0 || fc > 3 || tr < 0 || tr > 3 || tc < 0 || tc > 3) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Wrong input! Enter 4 numbers from 0 to 3: ";
            cin >> fr >> fc >> tr >> tc;
        }

        return Move<char>(tr, tc, player.get_symbol(), fr, fc);
    }
};

void play_memory() {
    shared_ptr<MemoryConsoleUI> ui = make_shared<MemoryConsoleUI>();
    shared_ptr<MemoryBoard> board = make_shared<MemoryBoard>();
    array<shared_ptr<Player<char>>, 2> players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}

void play_sus() {
    shared_ptr<SUSConsoleUI> ui = make_shared<SUSConsoleUI>();
    shared_ptr<SUSBoard> board = make_shared<SUSBoard>();
    array<shared_ptr<Player<char>>, 2> players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_in_a_row() {
    shared_ptr<FourInARowConsoleUI> ui = make_shared<FourInARowConsoleUI>();
    shared_ptr<FourInARowBoard> board = make_shared<FourInARowBoard>();
    array<shared_ptr<Player<char>>, 2> players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}

void play_five_by_five() {
    shared_ptr<FiveByFiveUI> ui = make_shared<FiveByFiveUI>();
    shared_ptr<FiveByFiveBoard> board = make_shared<FiveByFiveBoard>();
    array<shared_ptr<Player<char>>, 2> players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word_xo() {
    shared_ptr<WordXOUI> ui = make_shared<WordXOUI>();
    shared_ptr<WordXOBoard> board = make_shared<WordXOBoard>("dic.txt");
    array<shared_ptr<Player<char>>, 2> players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}

void play_misere() {
    shared_ptr<ConsoleUI<char>> ui = make_shared<ConsoleUI<char>>(3);
    shared_ptr<MisereBoard> board = make_shared<MisereBoard>();
    array<shared_ptr<Player<char>>, 2> players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}

void play_diamond() {
    shared_ptr<ConsoleUI<char>> ui = make_shared<ConsoleUI<char>>(3);
    shared_ptr<DiamondBoard> board = make_shared<DiamondBoard>();
    array<shared_ptr<Player<char>>, 2> players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_by_four() {
    shared_ptr<FourByFourConsoleUI> ui = make_shared<FourByFourConsoleUI>();
    shared_ptr<FourByFourBoard> board = make_shared<FourByFourBoard>();
    array<shared_ptr<Player<char>>, 2> players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid() {
    shared_ptr<ConsoleUI<char>> ui = make_shared<ConsoleUI<char>>(3);
    shared_ptr<PyramidTicTacToeBoard> board = make_shared<PyramidTicTacToeBoard>();
    array<shared_ptr<Player<char>>, 2> players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}

void play_infinity() {
    shared_ptr<InfinityUI> ui = make_shared<InfinityUI>();
    shared_ptr<InfinityBoard> board = make_shared<InfinityBoard>();
    array<shared_ptr<Player<char>>, 2> players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical() {
    shared_ptr<NumericalUI> ui = make_shared<NumericalUI>();
    shared_ptr<NumericalBoard> board = make_shared<NumericalBoard>();
    array<shared_ptr<Player<int>>, 2> players = ui->setup_players();

    GameEngine<int> game(board, players, ui);
    game.run();
}

int main() {
    int choice = -1;

    while (choice != 0) {
        cout << "\n==============================\n";
        cout << "   FCAI Board Games Menu\n";
        cout << "==============================\n";
        cout << "1. Memory X-O (3x3)\n";
        cout << "2. SUS Game (3x3)\n";
        cout << "3. Four-in-a-Row (6x7)\n";
        cout << "4. 5x5 Tic-Tac-Toe\n";
        cout << "5. Word Tic-Tac-Toe\n";
        cout << "6. Misere Tic-Tac-Toe\n";
        cout << "7. Diamond Tic-Tac-Toe\n";
        cout << "8. 4x4 Sliding Tic-Tac-Toe\n";
        cout << "9. Pyramid Tic-Tac-Toe\n";
        cout << "10. Infinity Tic-Tac-Toe\n";
        cout << "11. Numerical Tic-Tac-Toe\n";
        cout << "0. Exit\n";
        cout << "Choose a game: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = -1;
            cout << "Invalid choice. Try again.\n";
            continue;
        }

        if (choice == 1) {
            play_memory();
        }
        else if (choice == 2) {
            play_sus();
        }
        else if (choice == 3) {
            play_four_in_a_row();
        }
        else if (choice == 4) {
            play_five_by_five();
        }
        else if (choice == 5) {
            play_word_xo();
        }
        else if (choice == 6) {
            play_misere();
        }
        else if (choice == 7) {
            play_diamond();
        }
        else if (choice == 8) {
            play_four_by_four();
        }
        else if (choice == 9) {
            play_pyramid();
        }
        else if (choice == 10) {
            play_infinity();
        }
        else if (choice == 11) {
            play_numerical();
        }
        else if (choice != 0) {
            cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}
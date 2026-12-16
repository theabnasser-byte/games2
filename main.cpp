#include "BoardGame_Framework.h"
#include "Memory_Game.h"
#include "SUS_Game.h"
#include "FourInARow_Game.h"

using namespace std;
using namespace bgf;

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

int main() {
    int choice = -1;

    while (choice != 0) {
        cout << "\n==============================\n";
        cout << "   FCAI Board Games Menu\n";
        cout << "==============================\n";
        cout << "1. Memory X-O (3x3)\n";
        cout << "2. SUS Game (3x3)\n";
        cout << "3. Four-in-a-Row (6x7)\n";
        cout << "0. Exit\n";
        cout << "Choose a game: ";
        cin >> choice;

        if (choice == 1) {
            play_memory();
        }
        else if (choice == 2) {
            play_sus();
        }
        else if (choice == 3) {
            play_four_in_a_row();
        }
        else if (choice != 0) {
            cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}
#include "Numerical_TicTacToe.h"
#include <iostream>
#include <limits>
using namespace std;

NumericalBoard::NumericalBoard() : bgf::Board<int>(3, 3, 0) {}

bool NumericalBoard::number_used(int number) const {
    for (const auto& row : board)
        for (int value : row)
            if (value == number) return true;
    return false;
}

bool NumericalBoard::has_fifteen_line() const {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] && board[i][1] && board[i][2] &&
            board[i][0] + board[i][1] + board[i][2] == 15) return true;
        if (board[0][i] && board[1][i] && board[2][i] &&
            board[0][i] + board[1][i] + board[2][i] == 15) return true;
    }
    if (board[0][0] && board[1][1] && board[2][2] &&
        board[0][0] + board[1][1] + board[2][2] == 15) return true;
    if (board[0][2] && board[1][1] && board[2][0] &&
        board[0][2] + board[1][1] + board[2][0] == 15) return true;
    return false;
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int row = move.get_x();
    int col = move.get_y();
    int number = move.get_symbol();
    if (!in_bounds(row, col) || number < 1 || number > 9) return false;
    if (board[row][col] != 0 || number_used(number)) return false;
    board[row][col] = number;
    ++n_moves;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>&) const {
    // GameEngine calls this immediately after the active player's move.
    return has_fifteen_line();
}

bool NumericalBoard::is_draw(const bgf::Player<int>&) const {
    return n_moves == 9 && !has_fifteen_line();
}

vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int player_kind) const {
    vector<bgf::Move<int>> moves;
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) {
            if (board[row][col] != 0) continue;
            for (int number = 1; number <= 9; ++number) {
                bool correct_parity = (player_kind == 1) ? (number % 2 == 1) : (number % 2 == 0);
                if (correct_parity && !number_used(number))
                    moves.emplace_back(row, col, number);
            }
        }
    }
    return moves;
}

unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return make_unique<NumericalBoard>(*this);
}

NumericalUI::NumericalUI() : bgf::ConsoleUI<int>(3) {}

array<shared_ptr<bgf::Player<int>>, 2> NumericalUI::setup_players() {
    auto create_player = [](const string& label, int player_kind) -> shared_ptr<bgf::Player<int>> {
        string name;
        int choice = 1;
        cout << "Enter " << label << " name: ";
        getline(cin >> ws, name);
        cout << "Choose player type:\n1. Human\n2. Random Computer\n3. Smart AI (random baseline)\n> ";
        while (!(cin >> choice) || choice < 1 || choice > 3) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter 1, 2, or 3: ";
        }
        if (choice == 2 || choice == 3)
            return make_shared<bgf::RandomPlayer<int>>(name, player_kind);
        return make_shared<bgf::Player<int>>(name, player_kind, bgf::PlayerType::HUMAN);
    };

    cout << "\nNUMERICAL TIC-TAC-TOE\nPlayer 1 uses odd numbers: 1, 3, 5, 7, 9.\n"
         << "Player 2 uses even numbers: 2, 4, 6, 8.\n\n";
    return { create_player("Player 1 (Odd)", 1), create_player("Player 2 (Even)", 2) };
}

optional<bgf::Move<int>> NumericalUI::get_human_move(const bgf::Player<int>& player) {
    int row, col, number;
    bool odd_player = player.get_symbol() == 1;
    cout << player.get_name() << " (" << (odd_player ? "Odd" : "Even") << ")\n";
    cout << "Enter row, column, and number (0-based): ";
    if (!(cin >> row >> col >> number)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    if (number < 1 || number > 9 || (odd_player && number % 2 == 0) ||
        (!odd_player && number % 2 != 0)) {
        cout << "Invalid number for this player. Choose an unused "
             << (odd_player ? "odd" : "even") << " number from 1 to 9.\n";
        return nullopt;
    }
    return bgf::Move<int>(row, col, number);
}

void NumericalUI::display_board_matrix(const vector<vector<int>>& matrix) const {
    cout << "\n      0   1   2\n    -------------\n";
    for (int row = 0; row < 3; ++row) {
        cout << " " << row << " |";
        for (int col = 0; col < 3; ++col) {
            if (matrix[row][col] == 0) cout << "   |";
            else cout << " " << matrix[row][col] << " |";
        }
        cout << "\n    -------------\n";
    }
    cout << '\n';
}

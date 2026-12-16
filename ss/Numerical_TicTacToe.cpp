#include "Numerical_TicTacToe.h"

using namespace std;



NumericalBoard::NumericalBoard() : bgf::Board<int>(3, 3, EMPTY) {}

bool NumericalBoard::number_used(int number) const {
    for (const auto& row : board)
        for (int value : row)
            if (value == number) return true;
    return false;
}


bool NumericalBoard::has_fifteen_line() const {
    auto is_15 = [](int a, int b, int c) { return a && b && c && a + b + c == 15; };

    for (int i = 0; i < 3; ++i)
        if (is_15(board[i][0], board[i][1], board[i][2]) ||    
            is_15(board[0][i], board[1][i], board[2][i]))      
            return true;

    return is_15(board[0][0], board[1][1], board[2][2]) ||     
           is_15(board[0][2], board[1][1], board[2][0]);       
}

bool NumericalBoard::update_board(const bgf::Move<int>& m) {
    int r = m.get_x(), c = m.get_y(), number = m.get_symbol();

    if (!in_bounds(r, c) || number < 1 || number > 9) return false;
    if (board[r][c] != EMPTY || number_used(number)) return false;

    board[r][c] = number;
    ++n_moves;
    return true;
}


bool NumericalBoard::is_win(const bgf::Player<int>&) const {
    return has_fifteen_line();
}


bool NumericalBoard::is_draw(const bgf::Player<int>&) const {
    return !has_fifteen_line() && n_moves == rows * columns;
}

vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int player_kind) const {
    vector<bgf::Move<int>> moves;
    int first_number = (player_kind == 1) ? 1 : 2;      // odd: 1,3,5,7,9  even: 2,4,6,8

    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c) {
            if (board[r][c] != EMPTY) continue;
            for (int n = first_number; n <= 9; n += 2)
                if (!number_used(n)) moves.emplace_back(r, c, n);
        }
    return moves;
}

unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return make_unique<NumericalBoard>(*this);
}



NumericalUI::NumericalUI() : bgf::ConsoleUI<int>(3) {}

array<shared_ptr<bgf::Player<int>>, 2> NumericalUI::setup_players() {
    cout << "\nNUMERICAL TIC-TAC-TOE\n"
         << "Player 1 uses odd numbers:  1, 3, 5, 7, 9.\n"
         << "Player 2 uses even numbers: 2, 4, 6, 8.\n\n";

    array<shared_ptr<bgf::Player<int>>, 2> players;
    for (int i = 0; i < 2; ++i) {
        int kind = i + 1;                                
        cout << "Player " << kind << (kind == 1 ? " (Odd)\n" : " (Even)\n");
        auto type = prompt_player_type("player");
        auto name = prompt_player_name("player");

        if (type == bgf::PlayerType::HUMAN)
            players[i] = make_shared<bgf::Player<int>>(name, kind, type);
        else   
            players[i] = make_shared<bgf::RandomPlayer<int>>(name, kind);
    }
    return players;
}

optional<bgf::Move<int>> NumericalUI::get_human_move(const bgf::Player<int>& p) {
    int r = 0, c = 0, number = 0;
    bool odd_player = (p.get_symbol() == 1);
    cout << p.get_name() << " (" << (odd_player ? "Odd" : "Even")
         << ") enter row col number (0-based): ";

    if (!(cin >> r >> c >> number)) {   
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    if (number % 2 != p.get_symbol() % 2) {   
        cout << "You must use an unused " << (odd_player ? "odd" : "even") << " number.\n";
        return nullopt;
    }
    return bgf::Move<int>(r, c, number);
}

void NumericalUI::display_board_matrix(const vector<vector<int>>& matrix) const {
    cout << "\n      0   1   2\n    -------------\n";
    for (int r = 0; r < 3; ++r) {
        cout << " " << r << " |";
        for (int value : matrix[r])
            cout << " " << (value ? char('0' + value) : ' ') << " |";
        cout << "\n    -------------\n";
    }
    cout << '\n';
}

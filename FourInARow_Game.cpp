#include "FourInARow_Game.h"

// ==================== Board ====================

FourInARowBoard::FourInARowBoard() : Board<char>(6, 7, ' ') {
}

bool FourInARowBoard::update_board(const Move<char>& move) {
    int col = move.get_y();
    char sym = move.get_symbol();

    if (col < 0 || col > 6) {
        return false;
    }

    for (int r = 5; r >= 0; r--) {
        if (board[r][col] == ' ') {
            board[r][col] = sym;
            n_moves++;
            return true;
        }
    }

    return false;
}

bool FourInARowBoard::undo_move(const Move<char>& move) {
    int col = move.get_y();

    if (col < 0 || col > 6) {
        return false;
    }

    for (int r = 0; r < 6; r++) {
        if (board[r][col] != ' ') {
            board[r][col] = ' ';
            n_moves--;
            return true;
        }
    }

    return false;
}

bool FourInARowBoard::is_win(const Player<char>& player) const {
    char s = player.get_symbol();

    // Horizontal 
    for (int r = 0; r < 6; r++) {
        for (int c = 0; c <= 3; c++) {
            if (board[r][c] == s && board[r][c + 1] == s &&
                board[r][c + 2] == s && board[r][c + 3] == s) {
                return true;
            }
        }
    }

    // Vertical 
    for (int r = 0; r <= 2; r++) {
        for (int c = 0; c < 7; c++) {
            if (board[r][c] == s && board[r + 1][c] == s &&
                board[r + 2][c] == s && board[r + 3][c] == s) {
                return true;
            }
        }
    }

    // Diagonal down-right (\)
    for (int r = 0; r <= 2; r++) {
        for (int c = 0; c <= 3; c++) {
            if (board[r][c] == s && board[r + 1][c + 1] == s &&
                board[r + 2][c + 2] == s && board[r + 3][c + 3] == s) {
                return true;
            }
        }
    }

    // Diagonal up-right (/)
    for (int r = 3; r < 6; r++) {
        for (int c = 0; c <= 3; c++) {
            if (board[r][c] == s && board[r - 1][c + 1] == s &&
                board[r - 2][c + 2] == s && board[r - 3][c + 3] == s) {
                return true;
            }
        }
    }

    return false;
}

bool FourInARowBoard::is_draw(const Player<char>& player) const {
    return n_moves == 42 && !is_win(player);
}

unique_ptr<Board<char>> FourInARowBoard::clone() const {
    return make_unique<FourInARowBoard>(*this);
}

vector<Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;

    for (int col = 0; col < 7; col++) {
        if (board[0][col] == ' ') {
            moves.push_back(Move<char>(0, col, symbol));
        }
    }

    return moves;
}

// ==================== AI Player ====================

FourInARowAIPlayer::FourInARowAIPlayer(string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {
}

optional<Move<char>> FourInARowAIPlayer::choose_move() {
    const Board<char>* b = get_board_ptr();
    if (!b) return nullopt;

    unique_ptr<Board<char>> copy = b->clone();
    vector<Move<char>> moves = copy->get_valid_moves(symbol);
    if (moves.empty()) return nullopt;

    char opp = 'X';
    if (symbol == 'X') {
        opp = 'O';
    }

    Player<char> me(name, symbol, PlayerType::AI);
    Player<char> enemy("Enemy", opp, PlayerType::HUMAN);

    // 1. Try to win
    for (int i = 0; i < moves.size(); i++) {
        copy->update_board(moves[i]);
        if (copy->is_win(me)) {
            return moves[i];
        }
        copy->undo_move(moves[i]);
    }

    // 2. Block the enemy
    for (int i = 0; i < moves.size(); i++) {
        Move<char> enemy_move(0, moves[i].get_y(), opp);
        copy->update_board(enemy_move);
        if (copy->is_win(enemy)) {
            return moves[i];
        }
        copy->undo_move(enemy_move);
    }

    // 3. Play the middle column
    return moves[moves.size() / 2];
}

// ==================== Console UI ====================

FourInARowConsoleUI::FourInARowConsoleUI() : ConsoleUI<char>(3) {
}

array<shared_ptr<Player<char>>, 2> FourInARowConsoleUI::setup_players() {
    string name1 = prompt_player_name("Player X");
    PlayerType type1 = prompt_player_type("Player X");
    shared_ptr<Player<char>> p1;

    if (type1 == PlayerType::RANDOM) {
        p1 = make_shared<RandomPlayer<char>>(name1, 'X');
    }
    else if (type1 == PlayerType::AI) {
        p1 = make_shared<FourInARowAIPlayer>(name1, 'X');
    }
    else {
        p1 = make_shared<Player<char>>(name1, 'X', PlayerType::HUMAN);
    }

    string name2 = prompt_player_name("Player O");
    PlayerType type2 = prompt_player_type("Player O");
    shared_ptr<Player<char>> p2;

    if (type2 == PlayerType::RANDOM) {
        p2 = make_shared<RandomPlayer<char>>(name2, 'O');
    }
    else if (type2 == PlayerType::AI) {
        p2 = make_shared<FourInARowAIPlayer>(name2, 'O');
    }
    else {
        p2 = make_shared<Player<char>>(name2, 'O', PlayerType::HUMAN);
    }

    return { p1, p2 };
}

optional<Move<char>> FourInARowConsoleUI::get_human_move(const Player<char>& player) {
    int col;
    cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), enter column (0 to 6): ";
    cin >> col;

    while (col < 0 || col > 6) {
        cout << "Wrong column! Enter a number from 0 to 6: ";
        cin >> col;
    }

    return Move<char>(0, col, player.get_symbol());
}
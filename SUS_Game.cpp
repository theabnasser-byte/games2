#include "SUS_Game.h"

// helpar function to count how many "SUS" words are on the 3x3 board
int count_sus_words(const vector<vector<char>>& g) {
    int count = 0;

    for (int i = 0; i < 3; i++) {
        if (g[i][0] == 'S' && g[i][1] == 'U' && g[i][2] == 'S') {
            count++;
        }
        if (g[0][i] == 'S' && g[1][i] == 'U' && g[2][i] == 'S') {
            count++;
        }
    }

    if (g[0][0] == 'S' && g[1][1] == 'U' && g[2][2] == 'S') {
        count++;
    }
    if (g[0][2] == 'S' && g[1][1] == 'U' && g[2][0] == 'S') {
        count++;
    }

    return count;
}

// ==================== Board ====================

SUSBoard::SUSBoard() : Board<char>(3, 3, ' ') {
}

bool SUSBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (x < 0 || x > 2 || y < 0 || y > 2 || board[x][y] != ' ') {
        return false;
    }

    int before = count_sus_words(board);
    board[x][y] = sym;
    int after = count_sus_words(board);

    int points = after - before;
    if (sym == 'S') {
        score_S += points;
    }
    else {
        score_U += points;
    }

    n_moves++;
    return true;
}

bool SUSBoard::undo_move(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (x < 0 || x > 2 || y < 0 || y > 2 || board[x][y] == ' ') {
        return false;
    }

    char sym = board[x][y];
    int before = count_sus_words(board);
    board[x][y] = ' ';
    int after = count_sus_words(board);

    int points = before - after;
    if (sym == 'S') {
        score_S -= points;
    }
    else {
        score_U -= points;
    }

    n_moves--;
    return true;
}

bool SUSBoard::is_win(const Player<char>& player) const {
    if (n_moves < 9) {
        return false;
    }

    if (player.get_symbol() == 'S') {
        return score_S > score_U;
    }
    return score_U > score_S;
}

bool SUSBoard::is_lose(const Player<char>& player) const {
    if (n_moves < 9) {
        return false;
    }

    if (player.get_symbol() == 'S') {
        return score_S < score_U;
    }
    return score_U < score_S;
}

bool SUSBoard::is_draw(const Player<char>& player) const {
    return n_moves == 9 && score_S == score_U;
}

unique_ptr<Board<char>> SUSBoard::clone() const {
    return make_unique<SUSBoard>(*this);
}

vector<Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                moves.push_back(Move<char>(i, j, symbol));
            }
        }
    }

    return moves;
}

// ==================== AI Player ====================

SUSAIPlayer::SUSAIPlayer(string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {
}

optional<Move<char>> SUSAIPlayer::choose_move() {
    const Board<char>* b = get_board_ptr();
    if (!b) return nullopt;

    unique_ptr<Board<char>> copy = b->clone();
    vector<Move<char>> moves = copy->get_valid_moves(symbol);
    if (moves.empty()) return nullopt;

    char opp = 'S';
    if (symbol == 'S') {
        opp = 'U';
    }

    int current_sus = count_sus_words(copy->get_board_matrix());

    // 1. rry to score the most points right now
    int best_gain = 0;
    int best_index = -1;
    for (int i = 0; i < moves.size(); i++) {
        copy->update_board(moves[i]);
        int gain = count_sus_words(copy->get_board_matrix()) - current_sus;
        copy->undo_move(moves[i]);

        if (gain > best_gain) {
            best_gain = gain;
            best_index = i;
        }
    }
    if (best_index != -1) {
        return moves[best_index];
    }

    // 2. block the enemy from scoring next turn
    for (int i = 0; i < moves.size(); i++) {
        Move<char> enemy_move(moves[i].get_x(), moves[i].get_y(), opp);
        copy->update_board(enemy_move);
        int enemy_gain = count_sus_words(copy->get_board_matrix()) - current_sus;
        copy->undo_move(enemy_move);

        if (enemy_gain > 0) {
            return moves[i];
        }
    }

    // 3. Otherwise, play the middle available cell
    return moves[moves.size() / 2];
}

// ==================== Console UI ====================

SUSConsoleUI::SUSConsoleUI() : ConsoleUI<char>(3) {
}

array<shared_ptr<Player<char>>, 2> SUSConsoleUI::setup_players() {
    string name1 = prompt_player_name("Player S");
    PlayerType type1 = prompt_player_type("Player S");
    shared_ptr<Player<char>> p1;

    if (type1 == PlayerType::RANDOM) {
        p1 = make_shared<RandomPlayer<char>>(name1, 'S');
    }
    else if (type1 == PlayerType::AI) {
        p1 = make_shared<SUSAIPlayer>(name1, 'S');
    }
    else {
        p1 = make_shared<Player<char>>(name1, 'S', PlayerType::HUMAN);
    }

    string name2 = prompt_player_name("Player U");
    PlayerType type2 = prompt_player_type("Player U");
    shared_ptr<Player<char>> p2;

    if (type2 == PlayerType::RANDOM) {
        p2 = make_shared<RandomPlayer<char>>(name2, 'U');
    }
    else if (type2 == PlayerType::AI) {
        p2 = make_shared<SUSAIPlayer>(name2, 'U');
    }
    else {
        p2 = make_shared<Player<char>>(name2, 'U', PlayerType::HUMAN);
    }

    return { p1, p2 };
}

optional<Move<char>> SUSConsoleUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), enter row and col (0 to 2): ";
    cin >> x >> y;

    while (x < 0 || x > 2 || y < 0 || y > 2) {
        cout << "Wrong input! Enter two numbers from 0 to 2: ";
        cin >> x >> y;
    }

    return Move<char>(x, y, player.get_symbol());
}
#include "Numerical_TicTacToe.h"

using namespace std;

int main() {
    auto board = make_shared<NumericalBoard>();
    auto ui = make_shared<NumericalUI>();
    bgf::GameEngine<int> engine(board, ui->setup_players(), ui);
    engine.run();
    cout << "Thanks for playing Numerical Tic-Tac-Toe!\n";
}

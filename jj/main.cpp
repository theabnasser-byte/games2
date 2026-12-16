#include "Numerical_TicTacToe.h"
#include <iostream>
#include <memory>

int main() {
    auto board = std::make_shared<NumericalBoard>();
    auto ui = std::make_shared<NumericalUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<int> game(board, players, ui);
    game.run();
    std::cout << "Thanks for playing Numerical Tic-Tac-Toe!\n";
    return 0;
}

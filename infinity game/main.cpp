#include "BoardGame_Framework.h"
#include "InfinityGame.h"
#include <iostream>
#include <memory>
using namespace std;

int main() {
    auto ui = make_shared<InfinityUI>();
    auto board = make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();

    return 0;
}

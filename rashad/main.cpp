#include "WordXO_Game.h"
#include <memory>

int main() {
    auto board = std::make_shared<WordXOBoard>("dic.txt");
    auto ui = std::make_shared<WordXOUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();

    return 0;
}
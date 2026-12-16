#include "FiveByFive_Game.h"
#include <memory>

int main() {
    auto board = std::make_shared<FiveByFiveBoard>();
    auto ui = std::make_shared<FiveByFiveUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();

    return 0;
}

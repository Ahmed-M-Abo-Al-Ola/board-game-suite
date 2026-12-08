#include "common.h"
#include "Memory.h"
#include "memory.h"
#include <memory>

void play(std::shared_ptr<bgf::Board<char>> board, std::shared_ptr<bgf::UI<char>> ui) {
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Infinity Tic-Tac-Toe\n"
            << "2. Memory Tic-Tac-Toe\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) return 0;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
        case 0:  return 0;
        case 1: std::cout << "You chose Infinity Tic-Tac-Toe\n"; break;
        case 2: play(std::make_shared<MemoryBoard>(), std::make_shared<GridUI>('X', 'O')); break;
        default: std::cout << "Invalid choice. Try again.\n"; break;
        }
    }
}

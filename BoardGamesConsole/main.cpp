#include "common.h"
#include "memory.h"
#include "infinity.h"
#include "misere.h"
#include "diamond.h"
#include <memory>

void play(std::shared_ptr<bgf::Board<char>> board, std::shared_ptr<bgf::UI<char>> ui) {
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "       Board Game Suite\n"
            << "==============================\n"
            << "1.  SUS\n"
            << "2.  Four in a row\n"
            << "3.  5x5 Tic-Tac-Toe\n"
            << "4.  Word Tic-Tac-Toe\n"
            << "5.  Misère Tic-Tac-Toe\n"
            << "6.  Diamond Tic-Tac-Toe\n"
            << "7.  4x4 Tic-Tac-Toe\n"
            << "8.  Pyramid Tic-Tac-Toe\n"
            << "9.  Obstacles Tic-Tac-Toe\n"
            << "10. Infinity Tic-Tac-Toe\n"
            << "11. Memory Tic-Tac-Toe\n"
            << "0.  Exit\n"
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
        case 1: std::cout << "You chose SUS!"; break; // Put SUS logic here
        case 2: std::cout << "You chose Four in a row!"; break; // Put Four in a row logic here
        case 3: std::cout << "You chose 5x5 Tic-Tac-Toe!"; break; // Put 5x5 Tic-Tac-Toe logic here
        case 4: std::cout << "You chose Word Tic-Tac-Toe!"; break; // Put Word Tic-Tac-Toe logic here
        case 5: play(std::make_shared<MisereBoard>(), std::make_shared<MisereUI>('X', 'O')); break;
        case 6: play(std::make_shared<DiamondBoard>(), std::make_shared<DiamondUI>('X', 'O')); break;
        case 7: std::cout << "You chose 4x4 Tic-Tac-Toe!"; break; // Put 4x4 Tic-Tac-Toe logic here
        case 8: std::cout << "You chose Pyramid Tic-Tac-Toe!"; break; // Put Pyramid Tic-Tac-Toe logic here
        case 9: std::cout << "You chose Obstacles Tic-Tac-Toe!"; break; // Put Obstacles Tic-Tac-Toe logic here
        case 10: play(std::make_shared<InfinityBoard>(), std::make_shared<GridUI>('X', 'O')); break;
        case 11: play(std::make_shared<MemoryBoard>(), std::make_shared<GridUI>('X', 'O')); break;
        default: std::cout << "Invalid choice. Try again.\n"; break;
        }
    }
}

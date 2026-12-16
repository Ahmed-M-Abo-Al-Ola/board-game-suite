#include "sus.h"
#include "four_in_a_row.h"
#include "5x5.h"
#include "word.h"
#include "misere.h"
#include "diamond.h"
#include "4x4.h"
#include "pyramid.h"
#include "obstacles.h"
#include "infinity.h"
#include "memory.h"
#include <iostream>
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
            << "5.  Misere Tic-Tac-Toe\n"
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
        case 1: play(std::make_shared<SUSBoard>(), std::make_shared<SUSUI>()); break;
        case 2: play(std::make_shared<FourInARowBoard>(), std::make_shared<FourInARowUI>()); break;
        case 3: play(std::make_shared<FiveByFiveBoard>(), std::make_shared<FiveByFiveUI>()); break;
        case 4: play(std::make_shared<WordBoard>(), std::make_shared<WordUI>()); break;
        case 5: play(std::make_shared<MisereBoard>(), std::make_shared<MisereUI>()); break;
        case 6: play(std::make_shared<DiamondBoard>(), std::make_shared<DiamondUI>()); break;
        case 7: play(std::make_shared<FourByFourBoard>(), std::make_shared<FourByFourUI>()); break;
        case 8: play(std::make_shared<PyramidBoard>(), std::make_shared<PyramidUI>()); break;
        case 9: play(std::make_shared<ObstaclesBoard>(), std::make_shared<ObstaclesUI>()); break;
        case 10: play(std::make_shared<InfinityBoard>(), std::make_shared<GridUI>('X', 'O')); break;
        case 11: play(std::make_shared<MemoryBoard>(), std::make_shared<GridUI>('X', 'O')); break;
        default: std::cout << "Invalid choice. Try again.\n"; break;
        }
    }
}
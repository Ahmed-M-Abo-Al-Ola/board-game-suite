# board-game-suite

FCAI board games built on `BoardGame_Framework.h` (CS213, Assignment 3).

```
BoardGamesCore/      all game code, built as a static library
BoardGamesConsole/   console app with the menu (main.cpp)
BoardGamesDesktop/   Windows desktop GUI (bonus)
team.txt
```

Open `board-game-suite.slnx` in Visual Studio, or build the console app with any C++20 compiler:

```
g++ -std=c++20 -IBoardGamesCore BoardGamesConsole/main.cpp BoardGamesCore/*.cpp -o board-games
```

Run it from a folder that holds `dic.txt` (Word Tic-Tac-Toe needs it).

The zip holds the source code, `team.txt` and the report PDF.

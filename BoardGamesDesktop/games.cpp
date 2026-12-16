#include "games.h"
#include "sus.h"
#include "four_in_a_row.h"
#include "misere.h"
#include "diamond.h"
#include "5x5.h"
#include "word.h"
#include "infinity.h"
#include "memory.h"
#include "4x4.h"
#include "pyramid.h"
#include "obstacles.h"

namespace {

template <typename B>
std::function<BoardPtr()> board_of() {
	return [] { return std::make_shared<B>(); };
}

template <typename P>
std::function<PlayerPtr(const std::string&, char, char)> ai_of() {
	return [](const std::string& name, char sym, char opp) { return std::make_shared<P>(name, sym, opp); };
}

std::vector<GameInfo> make_games() {
	std::vector<GameInfo> list;

	GameInfo sus;
	sus.name = L"SUS";
	sus.rules = L"S and U fill the board. Most S-U-S lines wins.";
	sus.symbols = { 'S', 'U' };
	sus.input = Input::CELL;
	sus.make_board = board_of<SUSBoard>();
	sus.make_ai = ai_of<SUSMinimaxPlayer>();
	sus.score = [](const bgf::Board<char>& b) {
		const SUSBoard& board = static_cast<const SUSBoard&>(b);
		return L"S-U-S   S: " + std::to_wstring(board.get_score('S')) + L"   U: " + std::to_wstring(board.get_score('U'));
	};
	list.push_back(sus);

	GameInfo in_a_row;
	in_a_row.name = L"Four in a row";
	in_a_row.rules = L"Click a column to drop a mark. Four in a row wins.";
	in_a_row.symbols = { 'X', 'O' };
	in_a_row.input = Input::COLUMN;
	in_a_row.make_board = board_of<FourInARowBoard>();
	in_a_row.make_ai = ai_of<FourInARowMinimaxPlayer>();
	list.push_back(in_a_row);

	GameInfo misere;
	misere.name = L"Mis\u00e8re Tic-Tac-Toe";
	misere.rules = L"Whoever completes three in a row loses.";
	misere.symbols = { 'X', 'O' };
	misere.input = Input::CELL;
	misere.make_board = board_of<MisereBoard>();
	misere.make_ai = ai_of<MisereMinimaxPlayer>();
	list.push_back(misere);

	GameInfo diamond;
	diamond.name = L"Diamond Tic-Tac-Toe";
	diamond.rules = L"Win with a line of 3 and a line of 4 in different directions.";
	diamond.symbols = { 'X', 'O' };
	diamond.input = Input::CELL;
	diamond.make_board = board_of<DiamondBoard>();
	diamond.make_ai = ai_of<DiamondMinimaxPlayer>();
	list.push_back(diamond);

	GameInfo five;
	five.name = L"5x5 Tic-Tac-Toe";
	five.rules = L"After 24 moves, the player with more three-in-a-rows wins.";
	five.symbols = { 'X', 'O' };
	five.input = Input::CELL;
	five.make_board = board_of<FiveByFiveBoard>();
	five.make_ai = ai_of<FiveByFiveAI>();
	five.score = [](const bgf::Board<char>& b) {
		const Grid& g = b.get_board_matrix();
		return L"Lines   X: " + std::to_wstring(count_runs(g, 'X', 3)) + L"   O: " + std::to_wstring(count_runs(g, 'O', 3));
	};
	list.push_back(five);

	GameInfo word;
	word.name = L"Word Tic-Tac-Toe";
	word.rules = L"Spell a 3-letter word in any line to win.";
	word.symbols = { '1', '2' };
	word.input = Input::LETTER;
	word.make_board = board_of<WordBoard>();
	word.make_ai = ai_of<WordAI>();
	word.letters = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	word.needs_file = "dic.txt";
	list.push_back(word);

	GameInfo four;
	four.name = L"4x4 Tic-Tac-Toe";
	four.rules = L"Move one token a square at a time. Three in a row wins.";
	four.symbols = { 'X', 'O' };
	four.input = Input::FROM_TO;
	four.make_board = board_of<FourByFourBoard>();
	four.make_ai = ai_of<FourByFourAI>();
	list.push_back(four);

	GameInfo pyramid;
	pyramid.name = L"Pyramid Tic-Tac-Toe";
	pyramid.rules = L"Three in a row on the pyramid wins.";
	pyramid.symbols = { 'X', 'O' };
	pyramid.input = Input::CELL;
	pyramid.make_board = board_of<PyramidBoard>();
	pyramid.make_ai = ai_of<PyramidAI>();
	list.push_back(pyramid);

	GameInfo obstacles;
	obstacles.name = L"Obstacles Tic-Tac-Toe";
	obstacles.rules = L"Four in a row wins. Two obstacles appear after every round.";
	obstacles.symbols = { 'X', 'O' };
	obstacles.input = Input::CELL;
	obstacles.make_board = board_of<ObstaclesBoard>();
	obstacles.make_ai = ai_of<ObstaclesAI>();
	list.push_back(obstacles);

	GameInfo infinity;
	infinity.name = L"Infinity Tic-Tac-Toe";
	infinity.rules = L"Three in a row wins. Only the 6 newest marks stay on the board.";
	infinity.symbols = { 'X', 'O' };
	infinity.input = Input::CELL;
	infinity.make_board = board_of<InfinityBoard>();
	list.push_back(infinity);

	GameInfo memory;
	memory.name = L"Memory Tic-Tac-Toe";
	memory.rules = L"Three in a row wins. Marks stay hidden until the game ends.";
	memory.symbols = { 'X', 'O' };
	memory.input = Input::CELL;
	memory.make_board = board_of<MemoryBoard>();
	memory.score = [](const bgf::Board<char>& b) {
		return L"Marks placed: " + std::to_wstring(b.get_n_moves());
	};
	list.push_back(memory);

	return list;
}

}

const std::vector<GameInfo>& games() {
	static const std::vector<GameInfo> list = make_games();
	return list;
}

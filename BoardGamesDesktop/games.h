#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <functional>
#include <memory>
#include <string>
#include <vector>

enum class Input {
	CELL,
	LETTER,
	COLUMN,
	FROM_TO
};

using BoardPtr = std::shared_ptr<bgf::Board<char>>;
using PlayerPtr = std::shared_ptr<bgf::Player<char>>;

struct GameInfo {
	std::wstring name;
	std::wstring rules;
	std::array<char, 2> symbols;
	Input input;
	std::function<BoardPtr()> make_board;
	std::function<PlayerPtr(const std::string& name, int index, char sym, char opp)> make_ai;
	std::string letters;
	std::string needs_file;
	std::function<std::wstring(const bgf::Board<char>&)> score;
};

const std::vector<GameInfo>& games();

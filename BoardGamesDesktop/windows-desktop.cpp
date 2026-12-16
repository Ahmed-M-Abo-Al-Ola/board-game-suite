#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <algorithm>
#include <fstream>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "BoardGame_Framework.h"
#include "games.h"
#include "Resource.h"

#ifdef _MSC_VER
#pragma comment(linker, "/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")
#endif

namespace {

const int ID_GAME = 1;
const int ID_NEW = 2;
const int ID_TYPE = 3;
const int ID_LETTER = 5;
const int ID_CELL = 1000;
const UINT_PTR AI_TIMER = 1;
const UINT AI_DELAY = 450;

const int WIDTH = 540;
const int MARGIN = 24;
const int BOARD_TOP = 160;
const int BOARD_SIZE = 456;
const int HEIGHT = BOARD_TOP + BOARD_SIZE + 100;
const int GAP = 4;

const char BLANK_CELL = ' ';
const std::string DEAD = "#.";

const COLORREF INK = RGB(33, 37, 41);
const COLORREF MUTED = RGB(108, 117, 125);
const COLORREF PANEL = RGB(206, 212, 222);
const COLORREF CELL = RGB(250, 251, 253);
const COLORREF PRESSED = RGB(229, 234, 242);
const COLORREF FRESH = RGB(255, 241, 189);
const COLORREF PICKED = RGB(187, 219, 255);
const COLORREF SIDE[2] = { RGB(29, 92, 220), RGB(214, 40, 40) };
const COLORREF DONE = RGB(25, 135, 84);

const bgf::PlayerType TYPES[3] = { bgf::PlayerType::HUMAN, bgf::PlayerType::RANDOM, bgf::PlayerType::AI };
const wchar_t* TYPE_NAMES[3] = { L"Human", L"Random", L"Smart AI" };

struct App {
	HWND window = nullptr;
	HWND game_box = nullptr;
	HWND new_button = nullptr;
	HWND type_label[2] = {};
	HWND type_box[2] = {};
	HWND rules = nullptr;
	HWND letter_label = nullptr;
	HWND letter_box = nullptr;
	HWND status = nullptr;
	HWND info = nullptr;
	HFONT ui_font = nullptr;
	HFONT bold_font = nullptr;
	HFONT status_font = nullptr;
	HFONT cell_font = nullptr;
	HBRUSH white = nullptr;

	std::vector<HWND> cells;
	int rows = 0;
	int cols = 0;
	int cell = 0;
	int left = 0;
	int top = 0;

	const GameInfo* game = nullptr;
	std::unique_ptr<bgf::GameEngine<char>> engine;
	std::vector<std::vector<char>> shown;
	std::vector<std::vector<bool>> fresh;
	std::optional<std::pair<int, int>> origin;
	std::wstring note;
	bool waiting = false;
};

App app;

std::wstring widen(const std::string& s) {
	return std::wstring(s.begin(), s.end());
}

HFONT make_font(int height, int weight) {
	return CreateFontW(-height, 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
}

HWND add(const wchar_t* cls, const wchar_t* text, DWORD style, int x, int y, int w, int h, int id, HFONT font) {
	HWND hwnd = CreateWindowW(cls, text, WS_CHILD | WS_VISIBLE | style, x, y, w, h, app.window,
		(HMENU)(INT_PTR)id, GetModuleHandleW(nullptr), nullptr);
	SendMessageW(hwnd, WM_SETFONT, (WPARAM)font, TRUE);
	return hwnd;
}

bool is_dead(char c) {
	return DEAD.find(c) != std::string::npos;
}

bool file_exists(const std::string& path) {
	return std::ifstream(path).good();
}

std::string player_name(bgf::PlayerType type, char sym) {
	std::string label = type == bgf::PlayerType::AI ? "Smart AI" : type == bgf::PlayerType::RANDOM ? "Random" : "Player";
	return label + " " + sym;
}

int type_count() {
	return app.game->make_ai ? 3 : 2;
}

bgf::PlayerType chosen_type(int side) {
	int i = (int)SendMessageW(app.type_box[side], CB_GETCURSEL, 0, 0);
	return TYPES[std::clamp(i, 0, type_count() - 1)];
}

PlayerPtr make_player(int side) {
	const GameInfo& g = *app.game;
	char sym = g.symbols[side];
	char opp = g.symbols[1 - side];
	bgf::PlayerType type = chosen_type(side);
	std::string name = player_name(type, sym);
	if (type == bgf::PlayerType::AI) return g.make_ai(name, side, sym, opp);
	if (type == bgf::PlayerType::RANDOM) return std::make_shared<bgf::RandomPlayer<char>>(name, sym);
	return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
}

bool ai_turn() {
	return app.engine && app.engine->get_status() == bgf::GameStatus::IN_PROGRESS
		&& app.engine->get_current_player().get_type() != bgf::PlayerType::HUMAN;
}

COLORREF ink_of(char c) {
	for (int i = 0; i < 2; i++)
		if (c == app.game->symbols[i]) return SIDE[i];
	return INK;
}

void render() {
	const bgf::Board<char>& board = app.engine->get_board();
	std::vector<std::vector<char>> now = board.get_display_matrix();
	bool over = app.engine->get_status() != bgf::GameStatus::IN_PROGRESS;
	if (now != app.shown) {
		int placed = 0;
		for (int r = 0; r < app.rows; r++) {
			for (int c = 0; c < app.cols; c++) {
				char ch = now[r][c];
				app.fresh[r][c] = !app.shown.empty() && ch != app.shown[r][c] && ch != BLANK_CELL && !is_dead(ch);
				placed += app.fresh[r][c];
			}
		}
		if (placed > 1)
			for (auto& row : app.fresh) std::fill(row.begin(), row.end(), false);
	}

	for (int r = 0; r < app.rows; r++) {
		for (int c = 0; c < app.cols; c++) {
			char ch = now[r][c];
			HWND cell = app.cells[r * app.cols + c];
			EnableWindow(cell, !over && !is_dead(ch));
			InvalidateRect(cell, nullptr, FALSE);
		}
	}
	app.shown = now;

	std::wstring status;
	if (over) status = widen(app.engine->get_status_message());
	else {
		const bgf::Player<char>& p = app.engine->get_current_player();
		status = L"Turn: " + widen(p.get_name());
		if (p.get_type() != bgf::PlayerType::HUMAN) status += L"  ...";
		else if (app.game->input == Input::FROM_TO)
			status += app.origin ? L"  (pick the target)" : L"  (pick a piece)";
	}
	SetWindowTextW(app.status, status.c_str());

	std::wstring info = app.note;
	if (app.game->score) {
		if (!info.empty()) info += L"     ";
		info += app.game->score(board);
	}
	SetWindowTextW(app.info, info.c_str());
}

void schedule() {
	app.waiting = ai_turn();
	if (app.waiting) SetTimer(app.window, AI_TIMER, AI_DELAY, nullptr);
}

void layout_board() {
	for (HWND cell : app.cells) DestroyWindow(cell);
	app.cells.clear();
	if (app.cell_font) DeleteObject(app.cell_font);

	const bgf::Board<char>& board = app.engine->get_board();
	app.rows = board.get_rows();
	app.cols = board.get_columns();
	app.cell = std::min(140, BOARD_SIZE / std::max(app.rows, app.cols));
	app.left = (WIDTH - app.cell * app.cols) / 2;
	app.top = BOARD_TOP + (BOARD_SIZE - app.cell * app.rows) / 2;
	app.cell_font = make_font(app.cell * 11 / 20, FW_BOLD);

	for (int r = 0; r < app.rows; r++)
		for (int c = 0; c < app.cols; c++)
			app.cells.push_back(add(L"BUTTON", L"", BS_OWNERDRAW, app.left + c * app.cell + GAP / 2,
				app.top + r * app.cell + GAP / 2, app.cell - GAP, app.cell - GAP, ID_CELL + r * app.cols + c, app.cell_font));
	InvalidateRect(app.window, nullptr, TRUE);
}

void fill_types() {
	for (int side = 0; side < 2; side++) {
		int keep = (int)SendMessageW(app.type_box[side], CB_GETCURSEL, 0, 0);
		if (keep < 0) keep = side == 0 ? 0 : 2;
		SendMessageW(app.type_box[side], CB_RESETCONTENT, 0, 0);
		for (int i = 0; i < type_count(); i++)
			SendMessageW(app.type_box[side], CB_ADDSTRING, 0, (LPARAM)TYPE_NAMES[i]);
		SendMessageW(app.type_box[side], CB_SETCURSEL, std::min(keep, type_count() - 1), 0);
		std::wstring label = L"Player " + std::wstring(1, (wchar_t)app.game->symbols[side]);
		SetWindowTextW(app.type_label[side], label.c_str());
	}
}

void fill_letters() {
	bool letters = app.game->input == Input::LETTER;
	SendMessageW(app.letter_box, CB_RESETCONTENT, 0, 0);
	for (char c : app.game->letters) {
		wchar_t text[2] = { (wchar_t)c, 0 };
		SendMessageW(app.letter_box, CB_ADDSTRING, 0, (LPARAM)text);
	}
	SendMessageW(app.letter_box, CB_SETCURSEL, 0, 0);
	int w = WIDTH - 2 * MARGIN - (letters ? 150 : 0);
	SetWindowPos(app.rules, nullptr, 0, 0, w, 44, SWP_NOMOVE | SWP_NOZORDER);
	ShowWindow(app.letter_label, letters ? SW_SHOW : SW_HIDE);
	ShowWindow(app.letter_box, letters ? SW_SHOW : SW_HIDE);
}

void new_game() {
	KillTimer(app.window, AI_TIMER);
	app.engine = std::make_unique<bgf::GameEngine<char>>(app.game->make_board(),
		std::array<PlayerPtr, 2>{ make_player(0), make_player(1) }, nullptr);
	app.shown.clear();
	app.origin.reset();
	app.note.clear();
	layout_board();
	app.fresh.assign(app.rows, std::vector<bool>(app.cols, false));
	render();
	schedule();
}

void pick_game() {
	int i = (int)SendMessageW(app.game_box, CB_GETCURSEL, 0, 0);
	app.game = &games()[std::max(i, 0)];
	std::wstring rules = app.game->rules;
	if (!app.game->needs_file.empty() && !file_exists(app.game->needs_file))
		rules += L"\n" + widen(app.game->needs_file) + L" not found next to the app.";
	SetWindowTextW(app.rules, rules.c_str());
	fill_types();
	fill_letters();
	new_game();
}

void ai_step() {
	KillTimer(app.window, AI_TIMER);
	if (!ai_turn()) return;
	std::string name = app.engine->get_current_player().get_name();
	if (!app.engine->step_ai()) {
		app.waiting = false;
		app.note = widen(name) + L" found no move.";
		render();
		return;
	}
	app.note.clear();
	render();
	schedule();
}

std::optional<bgf::Move<char>> move_for(int r, int c) {
	char sym = app.engine->get_current_player().get_symbol();
	switch (app.game->input) {
	case Input::LETTER: {
		int i = (int)SendMessageW(app.letter_box, CB_GETCURSEL, 0, 0);
		return bgf::Move<char>(r, c, app.game->letters[std::max(i, 0)]);
	}
	case Input::COLUMN:
		return bgf::Move<char>(0, c, sym);
	case Input::FROM_TO: {
		if (!app.origin) {
			if (app.shown[r][c] == sym) app.origin = std::make_pair(r, c);
			return std::nullopt;
		}
		auto from = *app.origin;
		app.origin.reset();
		if (from == std::make_pair(r, c)) return std::nullopt;
		return bgf::Move<char>(r, c, sym, from.first, from.second);
	}
	default:
		return bgf::Move<char>(r, c, sym);
	}
}

void click(int index) {
	if (!app.engine || app.waiting || app.engine->get_status() != bgf::GameStatus::IN_PROGRESS) return;
	if (app.engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) return;
	auto move = move_for(index / app.cols, index % app.cols);
	if (!move) {
		render();
		return;
	}
	app.note = app.engine->submit_move(*move) ? L"" : L"Invalid move, try again.";
	render();
	schedule();
}

void draw_cell(const DRAWITEMSTRUCT* d) {
	int index = (int)d->CtlID - ID_CELL;
	int r = index / app.cols, c = index % app.cols;
	char ch = app.shown.empty() ? BLANK_CELL : app.shown[r][c];
	bool picked = app.origin && *app.origin == std::make_pair(r, c);

	COLORREF back = CELL;
	if (is_dead(ch)) back = PANEL;
	else if (picked) back = PICKED;
	else if (app.fresh[r][c]) back = FRESH;
	else if (d->itemState & ODS_SELECTED) back = PRESSED;

	HBRUSH brush = CreateSolidBrush(back);
	FillRect(d->hDC, &d->rcItem, brush);
	DeleteObject(brush);

	if (ch == BLANK_CELL || is_dead(ch)) return;
	wchar_t text[2] = { (wchar_t)ch, 0 };
	RECT rc = d->rcItem;
	SetBkMode(d->hDC, TRANSPARENT);
	SetTextColor(d->hDC, ink_of(ch));
	HGDIOBJ old = SelectObject(d->hDC, app.cell_font);
	DrawTextW(d->hDC, text, 1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	SelectObject(d->hDC, old);
}

void paint(HWND hwnd) {
	PAINTSTRUCT ps;
	HDC dc = BeginPaint(hwnd, &ps);
	if (app.rows > 0) {
		RECT panel = { app.left - GAP, app.top - GAP, app.left + app.cols * app.cell + GAP, app.top + app.rows * app.cell + GAP };
		HBRUSH brush = CreateSolidBrush(PANEL);
		FillRect(dc, &panel, brush);
		DeleteObject(brush);
	}
	EndPaint(hwnd, &ps);
}

void create_controls(HWND hwnd) {
	app.window = hwnd;
	app.white = (HBRUSH)GetStockObject(WHITE_BRUSH);
	app.ui_font = make_font(17, FW_NORMAL);
	app.bold_font = make_font(17, FW_SEMIBOLD);
	app.status_font = make_font(24, FW_BOLD);

	int x = MARGIN, w = WIDTH - 2 * MARGIN;
	add(L"STATIC", L"Game", SS_LEFT, x, 22, 60, 24, 0, app.bold_font);
	app.game_box = add(L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_VSCROLL | WS_TABSTOP, x + 64, 18, 270, 400, ID_GAME, app.ui_font);
	app.new_button = add(L"BUTTON", L"New game", BS_PUSHBUTTON | WS_TABSTOP, x + w - 120, 17, 120, 30, ID_NEW, app.bold_font);

	for (int side = 0; side < 2; side++) {
		int sx = x + side * (w / 2);
		app.type_label[side] = add(L"STATIC", L"", SS_LEFT, sx, 64, 80, 24, 0, app.bold_font);
		app.type_box[side] = add(L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_TABSTOP, sx + 84, 60, 140, 200, ID_TYPE + side, app.ui_font);
	}

	app.rules = add(L"STATIC", L"", SS_LEFT, x, 100, w - 150, 44, 0, app.ui_font);
	app.letter_label = add(L"STATIC", L"Letter", SS_RIGHT, x + w - 140, 104, 60, 24, 0, app.bold_font);
	app.letter_box = add(L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_VSCROLL | WS_TABSTOP, x + w - 70, 100, 70, 400, ID_LETTER, app.status_font);

	app.status = add(L"STATIC", L"", SS_CENTER, x, BOARD_TOP + BOARD_SIZE + 18, w, 32, 0, app.status_font);
	app.info = add(L"STATIC", L"", SS_CENTER, x, BOARD_TOP + BOARD_SIZE + 54, w, 24, 0, app.ui_font);

	for (const GameInfo& g : games())
		SendMessageW(app.game_box, CB_ADDSTRING, 0, (LPARAM)g.name.c_str());
	SendMessageW(app.game_box, CB_SETCURSEL, 0, 0);
	pick_game();
}

LRESULT CALLBACK window_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
	switch (msg) {
	case WM_CREATE:
		create_controls(hwnd);
		return 0;
	case WM_COMMAND: {
		int id = LOWORD(wp), code = HIWORD(wp);
		if (id == ID_NEW) new_game();
		else if (id == ID_GAME && code == CBN_SELCHANGE) pick_game();
		else if ((id == ID_TYPE || id == ID_TYPE + 1) && code == CBN_SELCHANGE) new_game();
		else if (id >= ID_CELL && id < ID_CELL + (int)app.cells.size()) click(id - ID_CELL);
		return 0;
	}
	case WM_TIMER:
		if (wp == AI_TIMER) ai_step();
		return 0;
	case WM_DRAWITEM:
		if ((int)wp >= ID_CELL) {
			draw_cell((const DRAWITEMSTRUCT*)lp);
			return TRUE;
		}
		break;
	case WM_CTLCOLORSTATIC: {
		HDC dc = (HDC)wp;
		HWND ctl = (HWND)lp;
		COLORREF color = INK;
		if (ctl == app.rules || ctl == app.info) color = MUTED;
		if (ctl == app.status && app.engine && app.engine->get_status() != bgf::GameStatus::IN_PROGRESS) color = DONE;
		SetTextColor(dc, color);
		SetBkColor(dc, RGB(255, 255, 255));
		return (LRESULT)app.white;
	}
	case WM_PAINT:
		paint(hwnd);
		return 0;
	case WM_DESTROY:
		KillTimer(hwnd, AI_TIMER);
		PostQuitMessage(0);
		return 0;
	}
	return DefWindowProcW(hwnd, msg, wp, lp);
}

}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int show) {
	WNDCLASSW wc = {};
	wc.lpfnWndProc = window_proc;
	wc.hInstance = instance;
	wc.lpszClassName = L"BoardGames";
	wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
	wc.hCursor = LoadCursorW(nullptr, (LPCWSTR)IDC_ARROW);
	wc.hIcon = LoadIconW(instance, MAKEINTRESOURCEW(IDI_WINDOWSDESKTOP));
	RegisterClassW(&wc);

	DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
	RECT rc = { 0, 0, WIDTH, HEIGHT };
	AdjustWindowRect(&rc, style, FALSE);
	HWND hwnd = CreateWindowW(L"BoardGames", L"Board Games", style, CW_USEDEFAULT, CW_USEDEFAULT,
		rc.right - rc.left, rc.bottom - rc.top, nullptr, nullptr, instance, nullptr);
	ShowWindow(hwnd, show);
	UpdateWindow(hwnd);

	MSG msg;
	while (GetMessageW(&msg, nullptr, 0, 0)) {
		TranslateMessage(&msg);
		DispatchMessageW(&msg);
	}
	return 0;
}

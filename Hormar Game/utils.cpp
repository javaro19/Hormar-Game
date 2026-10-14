#include "utils.hpp"
#include "exitcodes.hpp"
#include "objects.hpp"

#include <iostream>
#include <limits>
#include <chrono>
#include <thread>
#include <cstdlib>
#include <cctype>
#include <string>
#include <fstream>
#include <random>
#include <ios>
#include <cstdio>
#include <unordered_map>
#include <algorithm>
#include <cassert>
#include <stdexcept>
#include <print>
#include <string_view>
#include <cstddef>
#include <clocale>

#ifdef _WIN32
#	include <windows.h>
#endif

namespace detail {
	static std::mt19937 gen(std::random_device{}());
}

void console_clear() {
#ifdef _WIN32
	HANDLE h{ GetStdHandle(STD_OUTPUT_HANDLE) };
	CONSOLE_SCREEN_BUFFER_INFO info{};
	if (GetConsoleScreenBufferInfo(h, &info)) {
		DWORD chars_written{};
		DWORD size{ static_cast<DWORD>((info.srWindow.Right - info.srWindow.Left + 1) * (info.srWindow.Bottom - info.srWindow.Top + 1)) };
		COORD pos{ 0,0 };
		FillConsoleOutputCharacter(h, ' ', size, pos, &chars_written);
		FillConsoleOutputAttribute(h, info.wAttributes, size, pos, &chars_written);
		SetConsoleTextAttribute(h, info.wAttributes);
		SetConsoleCursorPosition(h, pos);
		return;
	}
#endif
	std::print("\033[0m\033[2J\033[H");
	std::fflush(stdout);
}

void wait_ms(int ms) {
	std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

void wait_s(int s) {
	std::this_thread::sleep_for(std::chrono::seconds(s));
}

void input_clear() {
	std::cin.clear();
	if (std::cin.peek() == EOF || std::cin.peek() == '\n') {
		std::cin.ignore();
	} else {
		std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
	}
}

void trim(std::string& s) {
	auto not_space{ [](unsigned char c) { return !std::isspace(c); } };
	s.erase(s.begin(), std::find_if(s.begin(), s.end(), not_space));
	s.erase(std::find_if(s.rbegin(), s.rend(), not_space).base(), s.end());
}

void to_lower(std::string& s) {
	static const std::unordered_map<unsigned char, unsigned char> pl_PL{
		{'Ą', 'ą'}, {'Ć', 'ć'}, {'Ę', 'ę'},
		{'Ł', 'ł'}, {'Ń', 'ń'}, {'Ó', 'ó'},
		{'Ś', 'ś'}, {'Ź', 'ź'}, {'Ż', 'ż'}
	};

	for (auto& c : s) {
		auto it{ pl_PL.find(static_cast<unsigned char>(c)) };
		if (it != pl_PL.end()) {
			c = static_cast<char>(it->second);
		} else {
			c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
		}
	}
}

void to_upper(std::string& s) {
	static const std::unordered_map<unsigned char, unsigned char> pl_PL{
		{'ą', 'Ą'}, {'ć', 'Ć'}, {'ę', 'Ę'},
		{'ł', 'Ł'}, {'ń', 'Ń'}, {'ó', 'Ó'},
		{'ś', 'Ś'}, {'ź', 'Ź'}, {'ż', 'Ż'}
	};

	for (auto& c : s) {
		auto it{ pl_PL.find(static_cast<unsigned char>(c)) };
		if (it != pl_PL.end()) {
			c = static_cast<char>(it->second);
		} else {
			c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
		}
	}
}

void show_console_cursor() {
#ifdef _WIN32
	HANDLE h{ GetStdHandle(STD_OUTPUT_HANDLE) };
	CONSOLE_CURSOR_INFO info{};
	if (GetConsoleCursorInfo(h, &info)) {
		info.bVisible = true;
		SetConsoleCursorInfo(h, &info);
		return;
	}
#endif // _WIN32
	std::print("\033[?25h");
	std::fflush(stdout);
}

void hide_console_cursor() {
#ifdef _WIN32
	HANDLE h{ GetStdHandle(STD_OUTPUT_HANDLE) };
	CONSOLE_CURSOR_INFO info{};
	if (GetConsoleCursorInfo(h, &info)) {
		info.bVisible = false;
		SetConsoleCursorInfo(h, &info);
		return;
	}
#endif // _WIN32
	std::print("\033[?25l");
	std::fflush(stdout);
}

void console_setup(const std::string& title) {
	std::string t{ title };
	trim(t);
	if (t.empty()) {
		throw std::invalid_argument("Title cannot be empty!");
	}

	hide_console_cursor();

#ifdef _WIN32
	SetConsoleTitleW(std::wstring(t.begin(), t.end()).c_str());
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
	std::setlocale(LC_ALL, ".UTF8");
#else
	std::setlocale(LC_ALL, "");
	std::print("\033]0;{}\007", t);
	std::fflush(stdout);
#endif // _WIN32
}

[[nodiscard]] int irandom(int x, int y) {
	assert(x <= y);
	if (x > y) {
		throw std::invalid_argument("x is greater than y!");
	}

	std::uniform_int_distribution<int> disc(x, y);
	return disc(detail::gen);
}

[[nodiscard]] double frandom(double x, double y) {
	assert(x <= y);
	if (x > y) {
		throw std::invalid_argument("x is greater than y!");
	}

	std::uniform_real_distribution<double> dist(x, y);
	return dist(detail::gen);
}

void uid_registry(Player& player) {
	std::ofstream file("registry.dat", std::ios::app);
	if (!file.is_open()) {
		std::println(stderr, "BŁĄD: Nie udało sie otworzyć pliku zawierającego spisy UID!");
		get();
		exit(OPEN_FILE_FAIL);
	}

	file << player.nickname << " : " << player.uid << "\n";

	file.close();
}

void uid(Player& player) {
	if (player.nickname == "JavarOwO") {
		player.uid = 1902009;
	} else {
		player.uid = static_cast<unsigned int>(irandom(100000, 999999));
	}

	uid_registry(player);
}

int licence_check_system(Game& game) {
	std::ifstream file("licence.dat");
	if (!file.is_open()) {
		std::println(stderr, "BŁĄD: Nie udało sie otworzyć pliku zawierającego klucz licencji!");
		get();
		return OPEN_FILE_FAIL;
	}

	std::string licence_key_from_file{};
	if (!(file >> licence_key_from_file)) {
		file.close();
		std::println(stderr, "BŁĄD: Plik licencji jest niepoprawny!");
		get();
		return LICENSE_FILE_CORRUPT;  
	}

	file.close();

	if (licence_key_from_file == game.LICENCE_KEY) {
		return OK;
	} else {
		std::println(stderr, "BŁĄD: Niepoprawny klucz licencji!");
		std::println(stderr, "\nZakup pełną wersję gry na stronie HormarRPG.pl");
		get(); 
		return LICENCE_FAIL;
	}

	return OK;
}

void dev_opti() {
	static auto start{ std::chrono::high_resolution_clock::now() };

	auto end{ std::chrono::high_resolution_clock::now() };
	float delta_time{ std::chrono::duration<float>(end - start).count() };
	start = end;

	if (delta_time <= 0.0f) {
		delta_time = 0.00001f;
	}

	float fps{ 1.0f / delta_time };

	std::print("FPS: ");
	if (fps > 1000000.0f) std::print("{:.2f}M", fps / 1000000.0f);
	else if (fps > 1000.0f) std::print("{:.2f}K", fps / 1000.0f);
	else std::print("{}", static_cast<int>(fps));
	std::println();
}

void dev_info(Player& player, Game& game) {
	player.power_score = static_cast<double>(player.hit_power) * static_cast<double>(player.hit_power) / (static_cast<double>(player.max_hp) + 50.0);
	std::print("\n\n\n ============================================= \n\n\n");

	std::print(
		"   PL_UID : {}\n"
		"   PL_NickName : {}\n"
		"   PL_Lvl : {}\n"
		"   PL_Exp : {}\n"
		"   PL_Mora : {}\n"
		"   PL_Hp : {}\n"
		"   PL_Health_Potions : {}\n"
		"   PL_Lottery_Tickets : {}\n"
		"   PL_Hit_Power : {}\n"
		"   PL_Power_Score : {:.2f}\n"
		"   PL_Matches : {}\n"
		"   PL_Wins : {}\n"
		"   PL_Draws : {}\n"
		"   PL_Escape : {}\n"
		"   PL_Health : {}\n"
		"   PL_Gender : {}\n"
		"   Game_Chapter : {}\n"
		"   PL_Equipment : ",
		player.uid, player.nickname, player.lvl, player.exp, player.mora,
		player.hp, player.health_potions, player.lottery_tickets, player.hit_power,
		player.power_score, player.matches, player.wins, player.draws, player.escape,
		player.heal, (player.gender == Gender::FEMALE) ? "Woman" : ((player.gender == Gender::MALE ? "Man" : "None")),
		game.chapter
	);

	std::ranges::for_each(player.equipment, [](auto& slot) {
		std::print("{} | ", slot);
	});

	std::print("\n\n\n ============================================= \n\n\n");

	get();
	console_clear();

	return;
}

void get() {
	std::string dummy{};

	std::getline(std::cin, dummy);
}

void white_line(unsigned int n) {
	for (size_t i{ 0 }; i < static_cast<size_t>(n); ++i) {
		std::print("\n");
	}
}

void clear_all() {
	console_clear();
	input_clear();
}
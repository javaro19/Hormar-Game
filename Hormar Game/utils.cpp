// Copyright (C) 2026 Amelia Misiek (Mela)
// SPDX-License-Identifier: GPL-3.0-or-later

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
#include <algorithm>
#include <cassert>
#include <stdexcept>
#include <print>
#include <cstddef>
#include <clocale>
#include <ranges>
#include <cstdint>

#ifdef _WIN32
	#ifndef NOMINMAX
		#define NOMINMAX
	#endif
	#include <windows.h>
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

void wait_ms(std::uint32_t ms) {
	std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

void wait_s(std::uint32_t s) {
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
	s.erase(s.begin(), std::ranges::find_if(s, not_space));
	auto last_non_space{ std::ranges::find_if(s | std::views::reverse, not_space) };
	s.erase(last_non_space.base(), s.end());
}

[[nodiscard]] std::string to_lower(std::string s) {
	std::ranges::transform(s, s.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
	return s;
}

[[nodiscard]] std::string to_upper(std::string s) {
	std::ranges::transform(s, s.begin(), [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
	return s;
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

[[nodiscard]] std::int32_t irandom(std::int32_t x, std::int32_t y) {
	assert(x <= y);
	if (x > y) {
		throw std::invalid_argument("x is greater than y!");
	}

	std::uniform_int_distribution<std::int32_t> disc(x, y);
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

	file << player.get_nickname() << " : " << player.get_uid() << "\n";

	file.close();
}

void uid(Player& player) {
	if (player.get_nickname() == "Melcia") {
		player.set_uid("1902009");
	} else {
		player.set_uid(std::to_string(irandom(100000, 999999)));
	}

	uid_registry(player);
}

void dev_info(Player& player, Game& game) {
	std::print("\n\n\n ============================================= \n\n\n");

	std::print(
		"   PL_UID : {}\n"
		"   PL_NickName : {}\n"
		"   PL_Lvl : {}\n"
		"   PL_Exp : {}\n"
		"   PL_Mora : {}\n"
		"   PL_Hp : {}\n"
		"   PL_Honor: {}\n"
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
		player.get_uid(), player.get_nickname(), player.get_lvl(), player.get_exp(), player.get_mora(),
		player.get_hp(), player.get_honor(), player.get_health_potions(), player.get_lottery_tickets(),
		player.get_hit_power(), player.get_power_score(), player.get_matches(), player.get_wins(), player.get_draws(),
		player.get_escapes(), player.get_heals(),
		(player.get_gender() == Gender::FEMALE) ? "Woman" : ((player.get_gender() == Gender::MALE ? "Man" : "None")),
		game.get_chapter()
	);

	std::ranges::for_each(player.get_equipment(), [is_first{true}](const std::uint32_t slot) mutable {
		if (is_first) {
			std::print("{}", slot);
			is_first = false;
		} else {
			std::print(" | {}", slot);
		}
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

void white_line(std::uint32_t n) {
	for (std::size_t i{ 0 }; i < static_cast<std::size_t>(n); ++i) {
		std::print("\n");
	}
}

void clear_all() {
	console_clear();
	input_clear();
}
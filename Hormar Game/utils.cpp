#include "utils.hpp"
#include "screen.hpp"
#include "exitcodes.hpp"
#include "objects.hpp"

#include <iostream>
#include <limits>
#include <chrono>
#include <thread>
#include <cstdlib>
#include <cctype>
#include <string>
#include <ctime>
#include <fstream>
#include <random>

#ifdef _WIN32
#	include <windows.h>
#undef max
#endif

void clean() {
	std::cout.flush();
#ifdef _WIN32
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_SCREEN_BUFFER_INFO info;
	if (GetConsoleScreenBufferInfo(h, &info)) {
		DWORD charsWritten;
		DWORD size = info.dwSize.X * info.dwSize.Y;
		COORD pos = { 0,0 };
		FillConsoleOutputCharacter(h, ' ', size, pos, &charsWritten);
		FillConsoleOutputAttribute(h, info.wAttributes, size, pos, &charsWritten);
		SetConsoleCursorPosition(h, pos);
	}
	else {
		std::cout << "\033[2J\033[H";
	}
#else
	std::cout << "\033[2J\033[H";
#endif
}

void wait_ms(int milisec) {
	std::this_thread::sleep_for(std::chrono::milliseconds(milisec));
}

void wait_s(int sec) {
	std::this_thread::sleep_for(std::chrono::seconds(sec));
}

void input_clean() {
	std::cin.clear();
	if (std::cin.rdbuf()->in_avail() > 0) {
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}
}

void to_lower(std::string& s) {
	for (auto& c : s) {
		c = std::tolower(static_cast<unsigned char>(c));
	}
}

void to_upper(std::string& s) {
	for (auto& c : s) {
		c = std::toupper(static_cast<unsigned char>(c));
	}
}

void windows_default() {
	SetConsoleTitle(L"Hormar Game");
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
}

int random(int x, int y) {
	static std::mt19937 gen(std::random_device{}());
	std::uniform_int_distribution<> disc(x, y);
	return disc(gen);
}

void uid_registry(Player& player) {
	std::ofstream file("registry.dat", std::ios::app);
	if (!file.is_open()) {
		std::cerr << "ERROR: Nie udalo sie otworzyc pliku zawierajacego spisy UID!" << std::endl;
		exit(OPEN_FILE_FAIL);
	}

	file << player.nickname << " : " << player.uid << std::endl;

	file.close();
}

void uid(Player& player) {
	if (player.nickname == "JavarOwO") {
		player.uid = 1902009;
	}
	else {
		player.uid = random(100000, 999999);
	}

	uid_registry(player);
}

int licence_check_system(Game& game) {
	std::ifstream file("licence.dat");
	if (!file.is_open()) {
		std::cerr << "ERROR: Nie udalo sie otworzyc pliku zawierajacego klucz licencji!" << std::endl;
		return OPEN_FILE_FAIL;
	}

	unsigned long long licence_key_from_file;
	if (!(file >> licence_key_from_file)) {
		file.close();
		std::cerr << "ERROR: Plik licencji jest niepoprawny!" << std::endl;
		return LICENSE_FILE_CORRUPT;  
	}

	file.close();

	if (licence_key_from_file == game.LICENCE_KEY) {
		return OK;
	}
	else {
		std::cerr << "ERROR: Niepoprawny klucz licencji!" << std::endl;
		std::cerr << "\nZakup pelna wersje gry na stronie HormarRPG.pl" << std::endl;
		return LICENCE_FAIL;
	}

	return OK;
}

void dev_opti() {
	static auto start = std::chrono::high_resolution_clock::now();

	auto end = std::chrono::high_resolution_clock::now();
	float delta_time = std::chrono::duration<float>(end - start).count();
	start = end;

	float fps = 1.0f / delta_time;

	std::cout << "FPS: ";
	if (fps > 1000000) std::cout << fps / 1000000 << "M";
	else if (fps > 1000) std::cout << fps / 1000 << "K";
	else std::cout << (int)fps;
	std::cout << std::endl;
}

void dev_info(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
	std::cout << "\n\n\n ============================================= \n\n\n";

	std::cout << "   PL_UID : " << player.uid << "\n"
		<< "   PL_NickName : " << player.nickname << "\n"
		<< "   PL_Lvl : " << player.lvl << "\n"
		<< "   PL_Exp : " << player.exp << "\n"
		<< "   PL_Mora : " << player.mora << "\n"
		<< "   PL_Hp : " << player.hp << "\n"
		<< "   PL_Health_Potions : " << player.health_potions << "\n"
		<< "   PL_Lottery_Tickets : " << player.lottery_tickets << "\n"
		<< "   PL_Hit_Power : " << player.hit_power << "\n"
		<< "   PL_Power_Score : " << player.power_score << "\n"
		<< "   PL_Matches : " << player.matches << "\n"
		<< "   PL_Wins : " << player.wins << "\n"
		<< "   PL_Draws : " << player.draws << "\n"
		<< "   PL_Escape : " << player.escape << "\n"
		<< "   PL_Health : " << player.heal << "\n"
		<< "   Game_Chapter : " << game.chapter << "\n"
		<< "   PL_Equipment : ";
	for (auto& slot : player.equipment) {
		std::cout << slot << " | ";
	}

	std::cout << "\n\n\n ============================================= \n\n\n";

	input_clean();
	std::cin.get();
	clean();

	game_menu(player, game, enemy, bprice);
}
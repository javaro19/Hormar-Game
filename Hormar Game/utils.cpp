#include "utils.hpp"
#include "screen.hpp"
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
#include <windows.h>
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
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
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
	SetConsoleTitle(L"Homar Game");
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
}

int random(int x, int y) {
	static std::mt19937 gen(std::random_device{}());
	std::uniform_int_distribution<> disc(x, y);
	return disc(gen);
}

void uid_registry(int& player_uid, const std::string& PLAYER_NICKNAME) {
	std::ofstream file("registry.dat", std::ios::app);
	if (!file.is_open()) {
		std::cerr << "ERROR: Nie udalo sie otworzyc pliku zawierajacego spisy UID!" << std::endl;
		exit(1);
	}

	file << PLAYER_NICKNAME << " : " << player_uid << std::endl;

	file.close();
}

void uid(int& player_uid, const std::string& PLAYER_NICKNAME) {
	if (PLAYER_NICKNAME == "JavarOwO") {
		player_uid = 1902009;
	}
	else {
		player_uid = random(100000, 999999);
	}

	uid_registry(player_uid, PLAYER_NICKNAME);
}

int licence_check_system(unsigned long long licence_key) {
	std::ifstream file("licence.dat");
	if (!file.is_open()) {
		std::cerr << "ERROR: Nie udalo sie otworzyc pliku zawierajacego klucz licencji!" << std::endl;
		return 1;
	}

	unsigned long long licence_key_from_file;
	if (!(file >> licence_key_from_file)) {
		file.close();
		std::cerr << "ERROR: Plik pusty lub z³y format!" << std::endl;
		return 3;  
	}

	file.close();

	if (licence_key_from_file == licence_key) {
		return 0;
	}
	else {
		std::cerr << "ERROR: Niepoprawny klucz licencji!" << std::endl;
		std::cerr << "\nZakup pelna wersje gry na stronie HomarRPG.pl" << std::endl;
		return 2;
	}

	return 0;
}

void mora_random_add_system(unsigned int x, unsigned int y, unsigned int& player_mora) {
	int add_mora = 0;

	add_mora = random(x, y);

	std::cout << "+" << add_mora << " MORA" << std::endl;

	player_mora += add_mora;
}

void exp_random_add_system(unsigned int x, unsigned int y, unsigned int& player_exp) {
	int add_exp = 0;

	add_exp = random(x, y);

	std::cout << "+" << add_exp << " EXP" << std::endl;

	player_exp += add_exp;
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

void dev_info(int player_uid, std::string player_nickname, unsigned int& player_mora, int& player_hp, unsigned int& chapter, unsigned int& player_lvl, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, int& player_hit_power, int& enemy_hit_power, unsigned int& player_exp, std::vector<int>& player_equipment) {
	std::cout << "\n\n\n ============================================= \n\n\n";

	std::cout << "PL_UID : " << player_uid << "\n"
		<< "PL_NickName : " << player_nickname << "\n"
		<< "PL_Exp : " << player_exp << "\n"
		<< "PL_Equipment : ";
	for (auto& slot : player_equipment) {
		std::cout << slot << " | ";
	}

	std::cout << "\n\n\n ============================================= \n\n\n";

	std::cin.get();
	input_clean();
	clean();

	game_menu(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power, player_exp, player_equipment, player_uid);
}
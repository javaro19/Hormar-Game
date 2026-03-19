// Przedmiot ostateczny: Pazur Kribblera

#include <iostream>
#include <vector>
#include <string>
#include "utils.h"
#include "choice.h"
#include "screen.h"
#include "gameplay.h"

// - NAPRAWA LOOTU
// - UPORZĄDKOWANIE KODU
// - OPTYMALIZACJA KODU

static void signature() {
	std::cout << "Mon code est un art >w<" << std::endl;
}

int main() {
	windows_default();

	const std::vector<std::string> GAME_NAME = { "Homar Game", "Homar - Game" };
	const std::string AUTHOR = "JavarOwO";
	const std::string STUDIO = "Javar S.A.";
	const unsigned long long LICENCE_KEY = 816785631;
	const double GAME_VERSION = 0.1;
	std::string player_nickname;
	int player_uid;
	unsigned int player_mora = 1000;
	int player_hp = 100;
	unsigned int player_exp = 100;
	unsigned int player_lvl = 1;
	int player_hit_power = 15;
	int enemy_hit_power = 5 + random(1,10);
	unsigned int chapter = 1;
	std::vector<int> player_equipment(6);

	int result = licence_check_system(LICENCE_KEY);
	if (result != 0) return result;

	welcome_screen(GAME_NAME);

	player_nickname_choice(player_nickname, player_hit_power);

	uid(player_uid, player_nickname);

	start_history(player_nickname, GAME_NAME, STUDIO);

	game_menu(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power, player_exp, player_equipment);

	for (auto& c : player_equipment) {
		std::cout << c << " ";
	}

	return 0;
}
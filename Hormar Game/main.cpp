// Przedmiot ostateczny: Pazur Kribblera

#include <iostream>
#include <vector>
#include <string>
#include "utils.hpp"
#include "choice.hpp"
#include "screen.hpp"
#include "gameplay.hpp"
#include "exitcodes.hpp"
#include "player.hpp"

// ADD: BAZAR SYSTEM

static void signature() {
	std::cout << "Mon code est un art >w<" << std::endl;
}
 
int main() {
	windows_default();

	const std::vector<std::string> GAME_NAME = { "Hormar Game", "Hormar - Game" };
	const std::string AUTHOR = "JavarOwO";
	const std::string STUDIO = "Javar S.A.";
	const unsigned long long LICENCE_KEY = 816785631;
	const double GAME_VERSION = 0.5;
	std::string player_nickname;
	unsigned int player_uid;
	unsigned int player_mora = 1000;
	int player_hp = 100;
	unsigned int player_exp = 100;
	unsigned int player_lvl = 1;
	unsigned int player_health_potions = 1;
	unsigned int player_hit_power = 15;
	unsigned int enemy_hit_power_base = 5;
	unsigned int chapter = 1;
	unsigned int player_matches = 0;
	unsigned int player_wins = 0;
	unsigned int player_draws = 0;
	unsigned int player_escape = 0;
	unsigned int player_heal = 0;
	std::vector<int> player_equipment(6);

	int result = licence_check_system(LICENCE_KEY);
	if (result != OK) return result;

	welcome_screen(GAME_NAME);

	player_nickname_choice(player_nickname, player_hit_power);

	uid(player_uid, player_nickname);

	//start_history(player_nickname, GAME_NAME, STUDIO);

	game_menu(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, player_uid, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);

	return OK;
}
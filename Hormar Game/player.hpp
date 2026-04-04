#pragma once
#include <vector>
#include <string>

struct Player {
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
	std::vector<int> player_equipment = { 0,0,0,0,0,0 };
};
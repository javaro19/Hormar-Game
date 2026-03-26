#pragma once
#include "utils.hpp"
#include "screen.hpp"
#include "exitcodes.hpp"
#include <iostream>
#include <vector>
#include <string>

void loot_system(std::vector<int>& player_equipment);
void lvl_system(unsigned int& player_exp, unsigned int& player_lvl, unsigned int& player_hit_power, unsigned int& enemy_hit_power_base, unsigned int& chapter);
void mora_random_add_system(unsigned int x, unsigned int y, unsigned int& player_mora);
void exp_random_add_system(unsigned int x, unsigned int y, unsigned int& player_exp);
void combat_system(int& player_hp, unsigned int& player_mora, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, unsigned int& player_hit_power, unsigned int& enemy_hit_power_base, unsigned int& player_exp, std::vector<int>& player_equipment, unsigned int chapter, unsigned int player_lvl, unsigned int player_uid, unsigned int player_health_potions, unsigned int& player_matches, unsigned int& player_wins, unsigned int& player_draws, unsigned int& player_heal, unsigned int& player_escape);
void healing_system(unsigned int& player_mora, int& player_hp, unsigned int& chapter, unsigned int& player_lvl, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, unsigned int& player_hit_power, unsigned int& enemy_hit_power_base, unsigned int& player_exp, std::vector<int>& player_equipment, unsigned int player_uid, unsigned int player_health_potions, unsigned int& player_matches, unsigned int& player_wins, unsigned int& player_draws, unsigned int& player_heal, unsigned int& player_escape);


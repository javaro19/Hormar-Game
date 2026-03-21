#pragma once
#include "utils.hpp"
#include "screen.hpp"
#include <iostream>
#include <vector>
#include <string>

void loot_system(std::vector<int>& player_equipment);
void lvl_system(unsigned int& player_exp, unsigned int& player_lvl, int& player_hit_power, int& enemy_hit_power, unsigned int& chapter);
void combat_system(int& player_hp, unsigned int& player_mora, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, int& player_hit_Ppower, int& enemy_hit_power, unsigned int& player_exp, std::vector<int>& player_equipment, unsigned int chapter, unsigned int player_lvl, int player_uid);
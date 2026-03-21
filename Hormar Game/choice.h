#pragma once
#include <iostream>
#include <string>
#include <array>
#include <vector>

void player_nickname_choice(std::string& pl_nickname, int& player_hit_power);
bool menu_choice(int& player_hp, unsigned int& player_mora, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, int& player_hit_power, int& enemy_hit_power, unsigned int& player_exp, std::vector<int>& player_equipment, unsigned int chapter, unsigned int player_lvl, int player_uid);
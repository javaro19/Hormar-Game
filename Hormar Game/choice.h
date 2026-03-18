#pragma once
#include <iostream>
#include <string>
#include <array>
#include <string_view>
#include <vector>

void player_nickname_choice(std::string& pl_nickname, int& player_hit_power);
bool menu_choice(int& player_hp, unsigned int& player_mora, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, int& player_hit_power, int& enemy_hit_power, unsigned int& player_exp, std::array<int, 6>& player_equipment);
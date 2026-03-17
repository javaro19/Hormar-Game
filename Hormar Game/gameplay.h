#ifndef GAMEPLAY_H
#define GAMEPLAY_H
#include "utils.h"
#include "screen.h"
#include <iostream>
#include <vector>
#include <string>
#include <array>
#include <string_view>

void loot_system(std::vector<std::string>& player_equipment);
void lvl_system(unsigned int& player_exp, unsigned int& player_lvl, int& player_hit_power, int& enemy_hit_power, unsigned int& chapter);
void combat_system(int& player_hp, unsigned int& player_mora, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, int& player_hit_Ppower, int& enemy_hit_power, unsigned int& player_exp, std::vector<std::string>& player_equipment);

#endif
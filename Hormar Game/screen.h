#ifndef SCREEN_H
#define SCREEN_H
#include "utils.h"
#include <iostream>
#include <string>
#include <string_view>
#include <cstdlib>
#include <vector>

void game_menu(unsigned int& player_mora, int& player_hp, unsigned int& chapter, unsigned int& player_lvl, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, int& player_hit_power, int& enemy_hit_power, unsigned int& player_exp, std::vector<std::string> player_equipment);
void welcome_screen(const std::vector<std::string> GAME_NAME);
void start_history(std::string& player_nickname, const std::vector<std::string> GAME_NAME, const std::string STUDIO);
void game_over_screen(std::string& player_nickname, const std::vector<std::string> GAME_NAME, const std::string STUDIO);

#endif

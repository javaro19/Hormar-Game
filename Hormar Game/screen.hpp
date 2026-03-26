#pragma once
#include "utils.hpp"
#include "exitcodes.hpp"
#include <iostream>
#include <string>
#include <cstdlib>
#include <vector>

void game_menu(unsigned int& player_mora, int& player_hp, unsigned int& chapter, unsigned int& player_lvl, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, unsigned int& player_hit_power, unsigned int& enemy_hit_power_base, unsigned int& player_exp, std::vector<int>& player_equipment, unsigned int player_uid, unsigned int player_health_potions, unsigned int& player_matches, unsigned int& player_wins, unsigned int& player_draws, unsigned int& player_heal, unsigned int& player_escape);
void welcome_screen(const std::vector<std::string> GAME_NAME);
void start_history(std::string& player_nickname, const std::vector<std::string> GAME_NAME, const std::string STUDIO);
void game_over_screen(std::string& player_nickname, const std::vector<std::string> GAME_NAME, const std::string STUDIO);
void equipment(unsigned int& player_mora, int& player_hp, unsigned int& chapter, unsigned int& player_lvl, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, unsigned int& player_hit_power, unsigned int& enemy_hit_power_base, unsigned int& player_exp, std::vector<int>& player_equipment, unsigned int player_uid, unsigned int player_health_potions, unsigned int& player_matches, unsigned int& player_wins, unsigned int& player_draws, unsigned int& player_heal, unsigned int& player_escape);
void stats(unsigned int& player_mora, int& player_hp, unsigned int& chapter, unsigned int& player_lvl, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, unsigned int& player_hit_power, unsigned int& enemy_hit_power_base, unsigned int& player_exp, std::vector<int>& player_equipment, unsigned int player_uid, unsigned int player_health_potions, unsigned int& player_matches, unsigned int& player_wins, unsigned int& player_draws, unsigned int& player_heal, unsigned int& player_escape);
void healing_menu(unsigned int& player_mora, int& player_hp, unsigned int& chapter, unsigned int& player_lvl, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, unsigned int& player_hit_power, unsigned int& enemy_hit_power_base, unsigned int& player_exp, std::vector<int>& player_equipment, unsigned int player_uid, unsigned int player_health_potions, unsigned int& player_matches, unsigned int& player_wins, unsigned int& player_draws, unsigned int& player_heal, unsigned int& player_escape);
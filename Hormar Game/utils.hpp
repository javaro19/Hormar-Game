#pragma once
#include "utils.hpp"
#include "screen.hpp"
#include "exitcodes.hpp"
#include <iostream>
#include <limits>
#include <chrono>
#include <thread>
#include <cstdlib>
#include <cctype>
#include <string>
#ifdef _WIN32
#include <windows.h>
#undef max
#endif

void clean();
void wait_ms(int milisec);
void wait_s(int sec);
void input_clean();
void to_lower(std::string& s);
void to_upper(std::string& s);
void windows_default();
int random(int x, int y);
void uid_registry(unsigned int& player_uid, const std::string& PLAYER_NICKNAME);
void uid(unsigned int& player_uid, const std::string& PLAYER_NICKNAME);
int licence_check_system(unsigned long long licence_key);
void dev_opti();
void dev_info(unsigned int player_uid, std::string player_nickname, unsigned int& player_mora, int& player_hp, unsigned int& chapter, unsigned int& player_lvl, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, unsigned int& player_hit_power, unsigned int& enemy_hit_power_base, unsigned int& player_exp, std::vector<int>& player_equipment, unsigned int player_health_potions, unsigned int& player_matches, unsigned int& player_wins, unsigned int& player_draws, unsigned int& player_heal, unsigned int& player_escape);
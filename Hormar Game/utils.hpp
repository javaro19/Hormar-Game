#pragma once

#	include "objects.hpp"

#	include <string>

void clean();
void wait_ms(int milisec);
void wait_s(int sec);
void input_clean();
void trim(std::string& s);
void to_lower(std::string& s);
void to_upper(std::string& s);
void console_setup(const std::string& title);
int irandom(int x, int y);
double frandom(double x, double y);
void uid_registry(Player& player);
void uid(Player& player);
int licence_check_system(Game& game);
void dev_opti();
void dev_info(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
void get();
void white_line(unsigned int n);
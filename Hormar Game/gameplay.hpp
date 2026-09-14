#pragma once

#	include "utils.hpp"
#	include "screen.hpp"
#	include "exitcodes.hpp"
#	include "objects.hpp"
#	include "bazar.hpp"

#	include <iostream>
#	include <vector>
#	include <string>
#	include <array>

void loot_system(Player& player);
void lvl_system(Player& player, Game& game, Enemy& enemy);
void mora_random_add_system(unsigned int x, unsigned int y, Player& player);
void exp_random_add_system(unsigned int x, unsigned int y, Player& player);
void combat_system(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
void healing_system(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
void lottery_system(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);


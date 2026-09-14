#pragma once

#	include "utils.hpp"
#	include "exitcodes.hpp"
#	include "objects.hpp"

#	include <iostream>
#	include <string>
#	include <cstdlib>
#	include <vector>
#	include <string_view>

void game_menu(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
void welcome_screen(Game& game);
void start_history(Player& player, Game& game);
void game_over_screen(Player& player, Game& game);
void equipment(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
void stats(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
void healing_menu(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
void bazar_menu(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
void chapter2_history(Player& player, Game& game);
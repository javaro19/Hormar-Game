#pragma once

#	include "utils.hpp"
#	include "gameplay.hpp"
#	include "bazar.hpp"
#	include "exitcodes.hpp"
#	include "objects.hpp"

#	include <iostream>
#	include <string>
#	include <array>
#	include <vector>

void player_nickname_choice(Player& player);
bool menu_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
bool healing_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
bool bazar_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
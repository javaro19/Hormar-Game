#pragma once

#	include "objects.hpp"

void player_nickname_choice(Player& player);
bool menu_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
bool healing_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
bool bazar_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
#pragma once

#include "objects.hpp"

void player_nickname_choice(Player& player);
void player_gender_choice(Player& player);
void menu_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
bool healing_choice(Player& player);
bool bazar_choice(Player& player, BazarPrice bprice);
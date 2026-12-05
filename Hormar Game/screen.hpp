// Copyright (C) 2026 Amelia Misiek (Mela)
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "objects.hpp"

void game_menu(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
void welcome_screen(Game& game);
void start_history(Player& player, Game& game);
void game_over_screen(Player& player, Game& game);
void equipment(Player& player);
void stats(Player& player, Game& game);
void healing_menu(Player& player);
void bazar_menu(Player& player, BazarPrice bprice);
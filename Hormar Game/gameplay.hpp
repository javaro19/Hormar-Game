// Copyright (C) 2026-2027 Amelia Misiek (Mela)
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "objects.hpp"

#include <cstdint>

void loot_system(Player& player);
void lvl_system(Player& player, Game& game, Enemy& enemy);
void mora_random_add_system(std::uint32_t x, std::uint32_t y, Player& player);
void exp_random_add_system(std::uint32_t x, std::uint32_t y, Player& player);
void honor_spend_system(Player& player, std::uint32_t enemy_hit_power);
void honor_add_system(Player& player, bool is_hero);
void combat_system(Player& player, Game& game, Enemy& enemy);
void healing_system(Player& player);
void lottery_system(Player& player);
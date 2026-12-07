// Copyright (C) 2026 Amelia Misiek (Mela)
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "objects.hpp"

void player_nickname_choice(Player& player);
void player_gender_choice(Player& player);
void menu_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
[[nodiscard]] bool healing_choice(Player& player);
[[nodiscard]] bool bazar_choice(Player& player, BazarPrice bprice);
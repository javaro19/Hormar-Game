// Copyright (C) 2026 Amelia Misiek (Mela)
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "objects.hpp"

void bazar_smith(Player& player);
[[nodiscard]] bool bazar_smith_choice(Player& player);
void bazar_smith_ostrze(Player& player);
void bazar_smith_sztylet(Player& player);

void bazar_wizard(Player& player);
[[nodiscard]] bool bazar_wizard_choice(Player& player);
void bazar_wizard_venom(Player& player);
void bazar_wizard_essence(Player& player);

void bazar_tracker(Player& player);
[[nodiscard]] bool bazar_tracker_choice(Player& player);
void bazar_tracker_kolczuga(Player& player);
void bazar_tracker_kusza(Player& player);

void bazar_hustler(Player& player);
[[nodiscard]] bool bazar_hustler_choice(Player& player);
void bazar_hustler_buy(Player& player);

void bazar_alchemist_potion(Player& player);
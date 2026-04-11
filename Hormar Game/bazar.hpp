#pragma once

#include "screen.hpp"
#include "utils.hpp"
#include "gameplay.hpp"
#include "choice.hpp"
#include "objects.hpp"
#include "exitcodes.hpp"

#include <iostream>

void bazar_smith(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
bool bazar_smith_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
void bazar_smith_ostrze(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
void bazar_smith_sztylet(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);

void bazar_wizard(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
bool bazar_wizard_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
void bazar_wizard_venom(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
void bazar_wizard_amulet(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);

void bazar_tracker(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
bool bazar_tracker_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
void bazar_tracker_kolczuga(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
void bazar_tracker_kusza(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);

void bazar_hustler(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
bool bazar_hustler_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
void bazar_hustler_buy(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);

void bazar_alchemist_potion(Player& player, Game& game, Enemy& enemy, BazarPrice bprice);
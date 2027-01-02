// Copyright (C) 2026-2027 Amelia Misiek (Mela)
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "objects.hpp"

#include <cstddef>
#include <cstdint>

void game_menu(Player& player, Game& game, Enemy& enemy);
void welcome_screen(Game& game);
void start_history(Player& player, Game& game);
void game_over_screen(Player& player, Game& game);
void equipment(Player& player);
void stats(Player& player, Game& game);
void healing_menu(Player& player);
void bazar_menu(Player& player);
void print_combat_intro(Player& player, Enemy& enemy, std::size_t enemy_idx, std::uint32_t enemy_hit_power, bool is_hero);
void print_turn_header(std::size_t turn);
void print_divider(std::size_t before_newlines, std::size_t after_newlines, std::size_t dash_count, char symbol = '-');
void print_continue_prompt();
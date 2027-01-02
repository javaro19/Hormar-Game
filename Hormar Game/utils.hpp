// Copyright (C) 2026-2027 Amelia Misiek (Mela)
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <cstdint>
#include <string>

class Player;
class Game;

void console_clear();
void wait_ms(std::uint32_t ms);
void wait_s(std::uint32_t s);
void input_clear();
void trim(std::string& s);
[[nodiscard]] std::string to_lower(std::string s);
[[nodiscard]] std::string to_upper(std::string s);
void show_console_cursor();
void hide_console_cursor();
void console_setup(const std::string& title);
[[nodiscard]] std::int32_t irandom(std::int32_t x, std::int32_t y);
[[nodiscard]] double frandom(double x, double y);
void uid_registry(Player& player);
void uid(Player& player);
void dev_info(Player& player, Game& game);
void get();
void white_line(std::uint32_t n);
void clear_all();
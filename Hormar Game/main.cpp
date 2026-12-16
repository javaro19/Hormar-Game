// Hormar Game
// Copyright (C) 2026 Amelia Misiek (Mela)
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.

#include "utils.hpp"
#include "choice.hpp"
#include "screen.hpp"
#include "exitcodes.hpp"
#include "objects.hpp"

#ifndef NDEBUG
	#include "tests.hpp"
#endif
 
int main() {
	#ifndef NDEBUG
		run_all_tests();
	#endif

	console_setup("Hormar Game");

	Player player{};
	Game game{};
	Enemy enemy{};
	BazarPrice bprice{};

	welcome_screen(game);

	player_nickname_choice(player);

	player_gender_choice(player);

	uid(player);

	start_history(player, game);

	game_menu(player, game, enemy, bprice);

	return OK;
}
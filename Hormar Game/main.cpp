// Copyright (c) Mela

#include "utils.hpp"
#include "choice.hpp"
#include "screen.hpp"
#include "exitcodes.hpp"
#include "objects.hpp"
 
int main() {
	console_setup("Hormar Game");

	Player player{};
	Game game{};
	Enemy enemy{};
	BazarPrice bprice{};

	int result{ licence_check_system(game) };
	if (result != OK) {
		return result;
	}

	welcome_screen(game);

	player_nickname_choice(player);

	player_gender_choice(player);

	uid(player);

	start_history(player, game);

	game_menu(player, game, enemy, bprice);

	return OK;
}
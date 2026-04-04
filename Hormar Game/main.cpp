// Przedmiot ostateczny: Pazur Kribblera

#include <iostream>
#include <vector>
#include <string>
#include "utils.hpp"
#include "choice.hpp"
#include "screen.hpp"
#include "gameplay.hpp"
#include "exitcodes.hpp"
#include "objects.hpp"

// ADD: BAZAR SYSTEM

static void signature() {
	std::cout << "Mon code est un art >w<" << std::endl;
}
 
int main() {
	windows_default();

	Player player;
	Game game;
	Enemy enemy;
	BazarPrice bprice;

	int result = licence_check_system(game);
	if (result != OK) return result;

	welcome_screen(game);

	player_nickname_choice(player);

	uid(player);

	//start_history(player_nickname, GAME_NAME, STUDIO);

	game_menu(player, game, enemy, bprice);

	return OK;
}
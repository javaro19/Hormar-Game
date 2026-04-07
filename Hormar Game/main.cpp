// Przedmiot ostateczny: Pazur Kribblera

#include "utils.hpp"
#include "choice.hpp"
#include "screen.hpp"
#include "gameplay.hpp"
#include "exitcodes.hpp"
#include "objects.hpp"

#include <iostream>
#include <vector>
#include <string>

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

	//start_history(player, game);

	game_menu(player, game, enemy, bprice);

	return OK;
}
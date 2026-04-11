#include "screen.hpp"
#include "utils.hpp"
#include "gameplay.hpp"
#include "choice.hpp"
#include "exitcodes.hpp"
#include "objects.hpp"

#include <iostream>
#include <string>
#include <cstdlib>
#include <vector>

void game_menu(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
	bool ok = false;
	std::string header_game_name = game.NAME[0];
	to_upper(header_game_name);

	do {
		clean();

		std::cout << "===========================\n"
			<< "       " << header_game_name << "\n"
			<< "===========================\n\n"
			<< "  Postac: " << player.nickname << "\n"
			<< "  Akt: " << game.chapter << " / 4\n"
			<< "  Mora: " << player.mora << "\n"
			<< "  Poziom postaci: " << player.lvl << "\n"
			<< "  HP: " << player.hp << " / 100\n\n"
			<< "===========================\n\n\n"
			<< "  1. Walka\n"
			<< "  2. Apteczka\n"
			<< "  3. Ekwipunek\n"
			<< "  4. Bazar\n"
			<< "  5. Statystyki\n"
			<< "  0. Wyjscie\n";

		ok = menu_choice(player, game, enemy, bprice);

	} while (!ok);
}

void loading_screen_s(int dot) {
	std::cout << " L O A D I N G" << std::endl;
	std::cout << "[ ";

	for (int i = 1; i <= 11; ++i) {
		std::cout << "." << std::flush;
		wait_s(dot);
	}

	std::cout << " ]";
}

void loading_screen_ms(int dot) {
	std::cout << " L O A D I N G" << std::endl;
	std::cout << "[ ";

	for (int i = 1; i <= 11; ++i) {
		std::cout << "." << std::flush;
		wait_ms(dot);
	}

	std::cout << " ]";
}

void welcome_screen(Game& game) {
	clean();
	std::string space = " ";

	for (char c : game.NAME[1]) {
		std::cout << space << c << std::flush << std::endl;
		space += " ";
		wait_ms(350);
	}

	wait_s(3);

	clean();
}

void start_history(Player& player, Game& game) {
	clean();

	std::string text1 = "Pewnego razu " + player.nickname + ", najlepszy wojownik krolestwa,\ndostal zadanie od dowodcy: zabic smoka zwanego Kribblerem,\nktory terroryzowal pobliskie wioski.\nZadanie bylo ekstremalnie niebezpieczne,\nale on nie zawahal sie ani przez chwile.";

	std::string text2 = "Dzielny lowca bez zbednego wahania wyruszyl w droge.\nPierwszym przystankiem byl zagajnik Ghuli,\ngdzies na poludnie od miasta zwanego Torneg.\nPrzy dobrych wiatrach podroz powinna trwac nie wiecej niz dwa tygodnie.";

	std::string text3 = "W trakcie wyprawy napotkal on jednak wiele niebezpieczenstw.\nBy pokonac Kribblera, musial stawic im czola.\nLos mial jednak co do niego inne plany...";

	std::string text4 = "Gra " + game.NAME[0] + " opiera sie na klasycznym systemie RPG.\nProducentem i wydawca jest studio " + game.STUDIO + "\nWszelkie prawa zastrzezone.";

	std::string text5 = "Powodzenia, " + player.nickname + "!";

	int load_time_1 = 65 + rand() % 21;

	for (char c : text1) {
		std::cout << c << std::flush;
		wait_ms(50);
	}

	for (int i = 0; i <= 3; ++i) {
		std::cout << "\n";
	}

	wait_s(2);

	for (char c : text2) {
		std::cout << c << std::flush;
		wait_ms(50);
	}

	for (int i = 0; i <= 3; ++i) {
		std::cout << "\n";
	}

	wait_s(2);

	for (char c : text3) {
		std::cout << c << std::flush;
		wait_ms(50);
	}

	for (int i = 0; i <= 3; ++i) {
		std::cout << "\n";
	}

	wait_s(1);

	std::cout << "\n\n\nKliknij dowolny przycisk aby kontunuowac\n\n\n" << std::endl;

	input_clean();

	std::cin.get();

	clean();

	loading_screen_ms(load_time_1);

	wait_s(3);

	clean();

	for (char c : text4) {
		std::cout << c << std::flush;
		wait_ms(50);
	}

	wait_s(4);

	clean();

	for (char c : text5) {
		std::cout << c << std::flush;
		wait_ms(65);
	}

	wait_s(1);

	for (int i = 0; i <= 3; ++i) {
		std::cout << "\n";
	}

	loading_screen_s(1);

	wait_s(3);

	clean();
}

void game_over_screen(Player& player, Game& game) {
	clean();

	std::string text1 = "Mimo ze " + player.nickname + " polegl podczas swojej\nbohaterskiej wedrowki, jego odwaga pozostanie w pamieci.\nKrolestwo oplakuje swojego najlepszego wojownika.";

	std::string text2 = "Kribbler, smok z piekla rodem, odebral mu zycie.\nAle legenda o dzielnym lowcy potworow nigdy nie zginie.";

	std::string text3 = "Wioski, ktore mial chronic, wspominaja go z szacunkiem.\n" + player.nickname + " stal sie symbolem odwagi, nawet w smierci.\nKrolestwo nigdy o nim nie zapomni.";

	std::string text4 = "Dziekujemy za gre w " + game.NAME[0] + ".\nCale studio " + game.STUDIO + " docenia Twoja odwage i poswiecenie dla krolestwa!";

	for (char c : text1) {
		std::cout << c << std::flush;
		wait_ms(50);
	}

	for (int i = 0; i <= 3; ++i) {
		std::cout << "\n";
	}

	wait_s(2);

	for (char c : text2) {
		std::cout << c << std::flush;
		wait_ms(50);
	}

	for (int i = 0; i <= 3; ++i) {
		std::cout << "\n";
	}

	wait_s(2);

	for (char c : text3) {
		std::cout << c << std::flush;
		wait_ms(50);
	}

	wait_s(1);

	std::cout << "\n\n\nKliknij dowolny przycisk aby kontunuowac\n\n\n" << std::endl;

	input_clean();

	std::cin.get();

	clean();

	for (char c : text4) {
		std::cout << c << std::flush;
		wait_ms(50);
	}

	std::cout << std::endl;

	exit(OK);
}

void equipment(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
	clean();

	size_t sztylet_count = 0, kusza_count = 0, jad_potwora_count = 0, kolczuga_count = 0, ostrze_count = 0;

	for (auto& slot : player.equipment) {
		switch (slot) {
		case SZTYLET_ID:
			sztylet_count++;
			break;
		case KUSZA_ID:
			kusza_count++;
			break;
		case JAD_POTWORA_ID:
			jad_potwora_count++;
			break;
		case KOLCZUGA_ID:
			kolczuga_count++;
			break;
		case OSTRZE_ID:
			ostrze_count++;
			break;
		}
	}

	std::cout << "===========================\n"
		<< "        EKWIPUNEK     \n"
		<< "===========================\n\n"
		<< "  Mikstura zdrowia: x" << player.health_potions << "\n"
		<< "  Los na loterie: x" << player.lottery_tickets << "\n"
		<< "  Sztylet: x" << sztylet_count << "\n"
		<< "  Kusza: x" << kusza_count << "\n"
		<< "  Jad Potwora: x" << jad_potwora_count << "\n"
		<< "  Kolczuga: x" << kolczuga_count << "\n"
		<< "  Ostrze: x" << ostrze_count << "\n\n"
		<< "===========================\n\n\n\n"
		<< "Kliknij dowolny przycisk aby wrocic\n";

	input_clean();

	std::cin.get();

	game_menu(player, game, enemy, bprice);
}

void stats(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
	player.power_score = (double)player.hit_power * player.hit_power / (player.max_hp + 50);

	std::cout << "=====================================\n"
		<< "         STATYSTYKI     \n"
		<< "=====================================\n\n"
		<< "  Nick: " << player.nickname << "\n"
		<< "  Akt: " << game.chapter << "\n"
		<< "  Mora: " << player.mora << "\n"
		<< "  Poziom postaci: " << player.lvl << "\n"
		<< "  Punkty doswiadczenia: " << player.exp << "\n"
		<< "  HP: " << player.hp << " / 100\n"
		<< "  Moc uderzenia: " << player.hit_power << "\n"
		<< std::fixed << std::setprecision(2)
		<< "  Wskaznik mocy: " << player.power_score << "\n"
		<< "  Rozegrane walki: " << player.matches << "\n"
		<< "  Wygrane walki: " << player.wins << "\n"
		<< "  Zremisowane walki: " << player.draws << "\n"
		<< "  Porzucone walki: " << player.escape << "\n"
		<< "  Uzyte mikstury leczace: " << player.heal << "\n\n"
		<< "=====================================\n\n\n\n"
		<< "Kliknij dowolny przycisk aby wrocic\n";

	input_clean();

	std::cin.get();

	game_menu(player, game, enemy, bprice);
}

void healing_menu(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
	bool ok = false;

	do {
		clean();

		std::cout << "===========================\n"
			<< "        APTECZKA     \n"
			<< "===========================\n\n"
			<< "  HP: " << player.hp << " / 100\n"
			<< "  Mikstura zdrowia: x" << player.health_potions << "\n\n"
			<< "===========================\n\n\n"
			<< "  1. Uzyj mikstury\n"
			<< "  2. Powrot\n";

		ok = healing_choice(player, game, enemy, bprice);

	} while (!ok);
}

void bazar_menu(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
	bool ok = false;

	do {
		clean();

		std::cout << "===========================\n"
			<< "          BAZAR       \n"
			<< "===========================\n\n\n"
			<< "  1. Kowal Borko\n"
			<< "  2. Mag Lahib\n"
			<< "  3. Tropicielka Zireael\n"
			<< "  4. Kanciarz Mietek\n"
			<< "  5. Alchemik Ronin\n"
			<< "  0. Powrot\n";

		ok = bazar_choice(player, game, enemy, bprice);

	} while (!ok);
}

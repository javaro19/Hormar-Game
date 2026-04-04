#include "screen.hpp"
#include "utils.hpp"
#include "gameplay.hpp"
#include "choice.hpp"
#include "exitcodes.hpp"
#include <iostream>
#include <string>
#include <cstdlib>
#include <vector>

void game_menu(unsigned int& player_mora, int& player_hp, unsigned int& chapter, unsigned int& player_lvl, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, unsigned int& player_hit_power, unsigned int& enemy_hit_power_base, unsigned int& player_exp, std::vector<int>& player_equipment, unsigned int player_uid, unsigned int player_health_potions, unsigned int& player_matches, unsigned int& player_wins, unsigned int& player_draws, unsigned int& player_heal, unsigned int& player_escape) {
	bool ok = false;
	std::string header_game_name = GAME_NAME[0];
	to_upper(header_game_name);

	do {
		clean();

		std::cout << "===========================\n"
			<< "         " << header_game_name << "\n"
			<< "===========================\n\n"
			<< "  Postac: " << player_nickname << "\n"
			<< "  Akt: " << chapter << " / 4\n"
			<< "  Mora: " << player_mora << "\n"
			<< "  Poziom postaci: " << player_lvl << "\n"
			<< "  HP: " << player_hp << " / 100\n\n"
			<< "===========================\n\n\n"
			<< "  1. Walka\n"
			<< "  2. Apteczka\n"
			<< "  3. Ekwipunek\n"
			<< "  4. Bazar\n"
			<< "  5. Statystyki\n"
			<< "  0. Wyjscie\n";

		ok = menu_choice(player_hp, player_mora, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, chapter, player_lvl, player_uid, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);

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

void welcome_screen(const std::vector<std::string> GAME_NAME) {
	clean();
	std::string space = " ";

	for (char c : GAME_NAME[1]) {
		std::cout << space << c << std::flush << std::endl;
		space += " ";
		wait_ms(350);
	}

	wait_s(3);

	clean();
}

void start_history(std::string& player_nickname, const std::vector<std::string> GAME_NAME, const std::string STUDIO) {
	clean();

	std::string text1 = "Pewnego razu " + player_nickname + ", najlepszy wojownik krolestwa,\ndostal zadanie od dowodcy: zabic smoka zwanego Kribblerem,\nktory terroryzowal pobliskie wioski.\nZadanie bylo ekstremalnie niebezpieczne,\nale on nie zawahal sie ani przez chwile.";

	std::string text2 = "Dzielny lowca bez zbednego wahania wyruszyl w droge.\nPierwszym przystankiem byl zagajnik Ghuli,\ngdzies na poludnie od miasta zwanego Torneg.\nPrzy dobrych wiatrach podroz powinna trwac nie wiecej niz dwa tygodnie.";

	std::string text3 = "W trakcie wyprawy napotkal on jednak wiele niebezpieczenstw.\nBy pokonac Kribblera, musial stawic im czola.\nLos mial jednak co do niego inne plany...";

	std::string text4 = "Gra " + GAME_NAME[0] + " opiera sie na klasycznym systemie RPG.\nProducentem i wydawca jest studio " + STUDIO + "\nWszelkie prawa zastrzezone.";

	std::string text5 = "Powodzenia, " + player_nickname + "!";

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

	std::cin.get();

	input_clean();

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

void game_over_screen(std::string& player_nickname, const std::vector<std::string> GAME_NAME, const std::string STUDIO) {
	clean();

	std::string text1 = "Mimo ze " + player_nickname + " polegl podczas swojej\nbohaterskiej wedrowki, jego odwaga pozostanie w pamieci.\nKrolestwo oplakuje swojego najlepszego wojownika.";

	std::string text2 = "Kribbler, smok z piekla rodem, odebral mu zycie.\nAle legenda o dzielnym lowcy potworow nigdy nie zginie.";

	std::string text3 = "Wioski, ktore mial chronic, wspominaja go z szacunkiem.\n" + player_nickname + " stal sie symbolem odwagi, nawet w smierci.\nKrolestwo nigdy o nim nie zapomni.";

	std::string text4 = "Dziekujemy za zagranie w " + GAME_NAME[0] + ".\nCale studio " + STUDIO + " docenia Twoja odwage i poswiecenie dla krolestwa!";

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

	std::cin.get();

	clean();

	for (char c : text4) {
		std::cout << c << std::flush;
		wait_ms(50);
	}

	std::cout << std::endl;

	exit(OK);
}

void equipment(unsigned int& player_mora, int& player_hp, unsigned int& chapter, unsigned int& player_lvl, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, unsigned int& player_hit_power, unsigned int& enemy_hit_power_base, unsigned int& player_exp, std::vector<int>& player_equipment, unsigned int player_uid, unsigned int player_health_potions, unsigned int& player_matches, unsigned int& player_wins, unsigned int& player_draws, unsigned int& player_heal, unsigned int& player_escape) {
	clean();

	size_t sztylet_count = 0, kusza_count = 0, jad_potwora_count = 0, kolczuga_count = 0, ostrze_count = 0;

	for (auto& slot : player_equipment) {
		switch (slot) {
		case 1:
			sztylet_count += 1;
			break;
		case 2:
			kusza_count += 1;
			break;
		case 3:
			jad_potwora_count += 1;
			break;
		case 4:
			kolczuga_count += 1;
			break;
		case 5:
			ostrze_count += 1;
			break;
		}
	}

	std::cout << "===========================\n"
		<< "        EKWIPUNEK     \n"
		<< "===========================\n\n"
		<< "  Mikstura zdrowia: x" << player_health_potions << "\n"
		<< "  Sztylet: x" << sztylet_count << "\n"
		<< "  Kusza: x" << kusza_count << "\n"
		<< "  Jad Potwora: x" << jad_potwora_count << "\n"
		<< "  Kolczuga: x" << kolczuga_count << "\n"
		<< "  Ostrze: x" << ostrze_count << "\n\n"
		<< "===========================\n\n\n\n"
		<< "Kliknij dowolny przycisk aby wrocic\n";

	std::cin.get();
	input_clean();

	game_menu(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, player_uid, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);
}

void stats(unsigned int& player_mora, int& player_hp, unsigned int& chapter, unsigned int& player_lvl, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, unsigned int& player_hit_power, unsigned int& enemy_hit_power_base, unsigned int& player_exp, std::vector<int>& player_equipment, unsigned int player_uid, unsigned int player_health_potions, unsigned int& player_matches, unsigned int& player_wins, unsigned int& player_draws, unsigned int& player_heal, unsigned int& player_escape) {

	std::cout << "=====================================\n"
		<< "         STATYSTYKI     \n"
		<< "=====================================\n\n"
		<< "  Nick: " << player_nickname << "\n"
		<< "  Akt: " << chapter << "\n"
		<< "  Mora: " << player_mora << "\n"
		<< "  Poziom postaci: " << player_lvl << "\n"
		<< "  Punkty doswiadczenia: " << player_exp << "\n"
		<< "  HP: " << player_hp << " / 100\n"
		<< "  Moc uderzenia: " << player_hit_power << "\n"
		<< "  Rozegrane walki: " << player_matches << "\n"
		<< "  Wygrane walki: " << player_wins << "\n"
		<< "  Zremisowane walki: " << player_draws << "\n"
		<< "  Porzucone walki: " << player_escape << "\n"
		<< "  Uzyte mikstury leczace: " << player_heal << "\n\n"
		<< "=====================================\n\n\n\n"
		<< "Kliknij dowolny przycisk aby wrocic\n";

	std::cin.get();
	input_clean();

	game_menu(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, player_uid, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);
}

void healing_menu(unsigned int& player_mora, int& player_hp, unsigned int& chapter, unsigned int& player_lvl, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, unsigned int& player_hit_power, unsigned int& enemy_hit_power_base, unsigned int& player_exp, std::vector<int>& player_equipment, unsigned int player_uid, unsigned int player_health_potions, unsigned int& player_matches, unsigned int& player_wins, unsigned int& player_draws, unsigned int& player_heal, unsigned int& player_escape) {
	bool ok = false;

	do {
		clean();

		std::cout << "===========================\n"
			<< "        APTECZKA     \n"
			<< "===========================\n\n"
			<< "  HP: " << player_hp << " / 100\n"
			<< "  Mikstura zdrowia: x" << player_health_potions << "\n\n"
			<< "===========================\n\n\n"
			<< "  1. Uzyj mikstury\n"
			<< "  2. Powrot\n";

		ok = healing_choice(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, player_uid, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);

	} while (!ok);
}

void bazar_menu(unsigned int& player_mora, int& player_hp, unsigned int& chapter, unsigned int& player_lvl, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, unsigned int& player_hit_power, unsigned int& enemy_hit_power_base, unsigned int& player_exp, std::vector<int>& player_equipment, unsigned int player_uid, unsigned int player_health_potions, unsigned int& player_matches, unsigned int& player_wins, unsigned int& player_draws, unsigned int& player_heal, unsigned int& player_escape) {
	bool ok = false;

	do {
		clean();

		std::cout << "===========================\n"
			<< "          BAZAR       \n"
			<< "===========================\n\n\n"
			<< "  1. Kowal Borko\n"
			<< "  2. Mag Lahib\n"
			<< "  3. Tropicielka Zireael\n"
			<< "  4. Sprzedawca Mietek\n"
			<< "  5. Alchemik Ronin\n"
			<< "  0. Powrot\n";

		ok = bazar_choice(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, player_uid, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);

	} while (!ok);
}

void bazar_smith(unsigned int& player_mora, int& player_hp, unsigned int& chapter, unsigned int& player_lvl, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, unsigned int& player_hit_power, unsigned int& enemy_hit_power_base, unsigned int& player_exp, std::vector<int>& player_equipment, unsigned int player_uid, unsigned int player_health_potions, unsigned int& player_matches, unsigned int& player_wins, unsigned int& player_draws, unsigned int& player_heal, unsigned int& player_escape) {
	bool ok = false;

	do {
		clean();

		std::cout << "===========================\n"
			<< "          BAZAR       \n"
			<< "       Kowal Borko       \n"
			<< "===========================\n\n\n"
			<< "  1. Ostrze\n"
			<< "  2. Sztylet\n"
			<< "  0. Powrot\n";

		ok = bazar_smith_choice(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, player_uid, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);
	} while (!ok);
}

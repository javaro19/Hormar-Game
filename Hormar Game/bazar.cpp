#include "bazar.hpp"
#include <iostream>

void bazar_smith(unsigned int& player_mora, int& player_hp, unsigned int& chapter, unsigned int& player_lvl, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, unsigned int& player_hit_power, unsigned int& enemy_hit_power_base, unsigned int& player_exp, std::vector<int>& player_equipment, unsigned int player_uid, unsigned int player_health_potions, unsigned int& player_matches, unsigned int& player_wins, unsigned int& player_draws, unsigned int& player_heal, unsigned int& player_escape) {
    const int OSTRZE_PRICE = 145, SZTYLET_PRICE = 145;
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

bool bazar_smith_choice(unsigned int& player_mora, int& player_hp, unsigned int& chapter, unsigned int& player_lvl, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, unsigned int& player_hit_power, unsigned int& enemy_hit_power_base, unsigned int& player_exp, std::vector<int>& player_equipment, unsigned int player_uid, unsigned int player_health_potions, unsigned int& player_matches, unsigned int& player_wins, unsigned int& player_draws, unsigned int& player_heal, unsigned int& player_escape) {
    int choice;

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::cerr << "ERROR: Nie udalo sie wczytac danych!\n";
        wait_s(2);
        return false;
    }

    switch (choice) {
    case 1:
        clean();

    case 0:
        clean();
        bazar_menu(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, player_uid, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);
        return true;
    default:
        clean();
        return false;
    }

    return true;
}

void bazar_smith_ostrze(unsigned int& player_mora, int& player_hp, unsigned int& chapter, unsigned int& player_lvl, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, unsigned int& player_hit_power, unsigned int& enemy_hit_power_base, unsigned int& player_exp, std::vector<int>& player_equipment, unsigned int player_uid, unsigned int player_health_potions, unsigned int& player_matches, unsigned int& player_wins, unsigned int& player_draws, unsigned int& player_heal, unsigned int& player_escape, const int OSTRZE_PRICE) {
    size_t sztylet_count = 0, ostrze_count = 0;

    for (auto& slot : player_equipment) {
        switch (slot) {
        case 1:
            sztylet_count += 1;
            break;
        case 5:
            ostrze_count += 1;
            break;
        }
    }

    int choice;
    clean();

    std::cout << "===========================\n"
        << "          BAZAR       \n"
        << "       Kowal Borko       \n"
        << "===========================\n"
        << "   Ostrze x1 = " << OSTRZE_PRICE << " MORA\n"
        << "   Posiadasz Ostrze: x" << ostrze_count << "\n"
        << "===========================\n\n\n"
        << " Borko: Dam ci " << OSTRZE_PRICE << " za sztuke. Ile ich dla mnie masz? : ";

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::cerr << "ERROR: Nie udalo sie wczytac danych!\n";
        wait_s(2);
        bazar_smith(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, player_uid, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);
    }

    if (choice > 0 && ostrze_count >= choice) {
        clean();
        size_t removed_count = 0;

        for (auto& slot : player_equipment) {
            if (removed_count == choice) break;

            if (slot == 5) {
                slot = 0;
                ++removed_count;
            }
        }

        unsigned int profit = choice * OSTRZE_PRICE;
        player_mora += profit;

        std::cout << "- Ostrze x" << choice << std::endl;
        std::cout << "\n";
        std::cout << "+ " << profit << " MORA";
        std::cout << "\n\n\nKliknij dowolny przycisk aby kontynuowac" << std::endl;
        input_clean();
        std::cin.get();
        clean();
        bazar_smith(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, player_uid, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);
    }
    else if (choice == 0) {
        clean();
        bazar_smith(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, player_uid, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);
    }
    else {
        clean();
        std::cout << " Borko: Chesz sprzedac cos, czego nie masz? Nie ze mna te numery!" << std::endl;
        wait_s(3);
        bazar_smith(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, player_uid, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);
    }
}

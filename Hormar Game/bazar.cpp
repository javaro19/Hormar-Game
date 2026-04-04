#include "bazar.hpp"
#include "objects.hpp"
#include <iostream>

void bazar_smith(Player& player, Game& game, Enemy& enemy, BazarPrice& bprice) {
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

		ok = bazar_smith_choice(player, game, enemy, bprice);
	} while (!ok);
}

bool bazar_smith_choice(Player& player, Game& game, Enemy& enemy, BazarPrice& bprice) {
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
        bazar_smith_ostrze(player, game, enemy, bprice);
        return true;
    case 0:
        clean();
        bazar_menu(player, game, enemy, bprice);
        return true;
    default:
        clean();
        return false;
    }

    return true;
}

void bazar_smith_ostrze(Player& player, Game& game, Enemy& enemy, BazarPrice& bprice) {
    size_t sztylet_count = 0, ostrze_count = 0;

    for (auto& slot : player.equipment) {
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
        << "   Ostrze x1 = " << bprice.OSTRZE << " MORA\n"
        << "   Posiadasz Ostrze: x" << ostrze_count << "\n"
        << "===========================\n\n\n"
        << " Borko: Dam ci " << bprice.OSTRZE << " za sztuke. Ile ich dla mnie masz? : ";

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::cerr << "ERROR: Nie udalo sie wczytac danych!\n";
        wait_s(2);
        bazar_smith(player, game, enemy, bprice);
    }

    if (choice > 0 && ostrze_count >= choice) {
        clean();
        size_t removed_count = 0;

        for (auto& slot : player.equipment) {
            if (removed_count == choice) break;

            if (slot == 5) {
                slot = 0;
                ++removed_count;
            }
        }

        unsigned int profit = choice * bprice.OSTRZE;
        player.mora += profit;

        std::cout << "- Ostrze x" << choice << std::endl;
        std::cout << "\n";
        std::cout << "+ " << profit << " MORA";
        std::cout << "\n\n\nKliknij dowolny przycisk aby kontynuowac" << std::endl;
        input_clean();
        std::cin.get();
        clean();
        bazar_smith(player, game, enemy, bprice);
    }
    else if (choice == 0) {
        clean();
        bazar_smith(player, game, enemy, bprice);
    }
    else {
        clean();
        std::cout << " Borko: Chcesz sprzedac cos, czego nie masz? Nie ze mna te numery!" << std::endl;
        wait_s(3);
        bazar_smith_ostrze(player, game, enemy, bprice);
    }
}

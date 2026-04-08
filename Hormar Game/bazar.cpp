#include "screen.hpp"
#include "utils.hpp"
#include "gameplay.hpp"
#include "choice.hpp"
#include "objects.hpp"
#include "exitcodes.hpp"

#include <iostream>

void bazar_smith(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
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

bool bazar_smith_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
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
        break;
    case 2:
        clean();
        bazar_smith_sztylet(player, game, enemy, bprice);
        break;
    case 0:
        clean();
        bazar_menu(player, game, enemy, bprice);
        break;
    default:
        clean();
        return false;
    }

    return true;
}

void bazar_smith_ostrze(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    size_t ostrze_count = 0;

    for (auto& slot : player.equipment) {
        if (slot == OSTRZE_ID) ostrze_count++;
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

            if (slot == OSTRZE_ID) {
                slot = EMPTY_ID;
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

void bazar_smith_sztylet(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    size_t sztylet_count = 0;

    for (auto& slot : player.equipment) {
        if (slot == SZTYLET_ID) sztylet_count++;
    }

    int choice;
    clean();

    std::cout << "===========================\n"
        << "          BAZAR       \n"
        << "       Kowal Borko       \n"
        << "===========================\n"
        << "   Sztylet x1 = " << bprice.SZTYLET << " MORA\n"
        << "   Posiadasz Sztylet: x" << sztylet_count << "\n"
        << "===========================\n\n\n"
        << " Borko: Dam ci " << bprice.SZTYLET << " za sztuke. Ile ich dla mnie masz? : ";

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::cerr << "ERROR: Nie udalo sie wczytac danych!\n";
        wait_s(2);
        bazar_smith(player, game, enemy, bprice);
    }

    if (choice > 0 && sztylet_count >= choice) {
        clean();
        size_t removed_count = 0;

        for (auto& slot : player.equipment) {
            if (removed_count == choice) break;

            if (slot == SZTYLET_ID) {
                slot = EMPTY_ID;
                ++removed_count;
            }
        }

        unsigned int profit = choice * bprice.SZTYLET;
        player.mora += profit;

        std::cout << "- Sztylet x" << choice << std::endl;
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
        bazar_smith_sztylet(player, game, enemy, bprice);
    }
}

void bazar_wizard(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    bool ok = false;

    do {
        clean();

        std::cout << "===========================\n"
            << "          BAZAR       \n"
            << "        Mag Lahib       \n"
            << "===========================\n\n\n"
            << "  1. Jad Potwora\n"
            << "  0. Powrot\n";

        ok = bazar_wizard_choice(player, game, enemy, bprice);
    } while (!ok);
}

bool bazar_wizard_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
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
        bazar_wizard_venom(player, game, enemy, bprice);
        break;
    case 0:
        clean();
        bazar_menu(player, game, enemy, bprice);
        break;
    default:
        clean();
        return false;
    }

    return true;
}

void bazar_wizard_venom(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    size_t jad_potwora_count = 0;

    for (auto& slot : player.equipment) {
        if (slot == JAD_POTWORA_ID) jad_potwora_count++;
    }

    int choice;
    clean();

    std::cout << "================================\n"
        << "          BAZAR       \n"
        << "        Mag Lahib       \n"
        << "================================\n"
        << "   Jad Potwora x1 = " << bprice. JAD_POTWORA << " MORA\n"
        << "   Posiadasz Jad Potwora: x" << jad_potwora_count << "\n"
        << "================================\n\n\n"
        << " Lahib: Dam ci " << bprice.JAD_POTWORA << " za fiolke. Ile udalo ci sie ich zebrac? : ";

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::cerr << "ERROR: Nie udalo sie wczytac danych!\n";
        wait_s(2);
        bazar_wizard(player, game, enemy, bprice);
    }

    if (choice > 0 && jad_potwora_count >= choice) {
        clean();
        size_t removed_count = 0;

        for (auto& slot : player.equipment) {
            if (removed_count == choice) break;

            if (slot == JAD_POTWORA_ID) {
                slot = EMPTY_ID;
                ++removed_count;
            }
        }

        unsigned int profit = choice * bprice.JAD_POTWORA;
        player.mora += profit;

        std::cout << "- Jad Potwora x" << choice << std::endl;
        std::cout << "\n";
        std::cout << "+ " << profit << " MORA";
        std::cout << "\n\n\nKliknij dowolny przycisk aby kontynuowac" << std::endl;
        input_clean();
        std::cin.get();
        clean();
        bazar_wizard(player, game, enemy, bprice);
    }
    else if (choice == 0) {
        clean();
        bazar_wizard(player, game, enemy, bprice);
    }
    else {
        clean();
        std::cout << " Lahib: Mnie nie oszukasz. Jesli nie masz towaru to idz go poszukaj" << std::endl;
        wait_s(3);
        bazar_wizard_venom(player, game, enemy, bprice);
    }
}

void hustler(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {

}
